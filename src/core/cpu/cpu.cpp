#include "core/cpu/cpu.hpp"

#include <config.hpp>

#include "core/cpu/cpuState.hpp"
#include "core/memory/memory.hpp"

#include <format>
#include <array>
#include <optional>
#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdint>
#include <cstring>

constexpr std::array<std::string_view, 32> reg_names = {
    "zero", "ra", "sp", "gp",
    "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1",
    "a2", "a3", "a4", "a5",
    "a6", "a7", "s2", "s3",
    "s4", "s5", "s6", "s7",
    "s8", "s9", "s10", "s11",
    "t3", "t4", "t5", "t6"
};

std::string CPU::reg_name(uint32_t reg)
{
    return std::string(reg_names[reg]);
}

CPU::CPU(
    Memory& memory
) : memory(memory),
    halted(false)
{
    for(int i = 0; i < 32; i++)
        state.regs[i] = 0;
    state.pc = 0;
}

void CPU::fatal(const char* cause)
{
    auto instruction = memory.read32(state.pc);

    std::cout
        << "CPU FATAL, PC = 0x"
        << std::hex << state.pc
        << " INST = 0x"
        << instruction.value
        << "\n Cause: "
        << cause
        << std::dec << '\n';

    state.pc = config::fatal_handler_pc;
}

CPUState CPU::copyState()
{
    CPUState stateCopy;
    memcpy(stateCopy.regs, state.regs, 32 * sizeof(uint32_t));
    stateCopy.pc = state.pc;
    return stateCopy;
}

int32_t CPU::sign_extend(uint32_t value, unsigned bits)
{
    if(bits == 32)
        return static_cast<int32_t>(value);

    uint32_t mask = 1u << (bits - 1);

    if(value & mask)
        value |= ~0u << bits;

    return static_cast<int32_t>(value);
}

std::optional<uint32_t> CPU::tryFetch()
{
    MemoryReadResult<uint32_t> result = memory.read32(state.pc);
    if(result.accessResult != MemoryAccessResult::OK)
        return std::nullopt;

    return result.value;
}

void CPU::ensureRegZero()
{
    state.regs[0] = 0;
}

void CPU::dump_trace()
{
    std::cerr << "\n=== CPU TRACE ===\n";

    for(size_t i = 0; i < config::trace_size; ++i)
    {
        const auto& e = trace[(trace_pos + i) % config::trace_size];

        std::cerr
            << "PC=0x" << std::hex << e.pc
            << "\tINST=0x" << e.instruction << '\n'
            << "\tWD: " << e.whatsDone << '\n'
            << "\n";

        std::cerr << "\n"
            << std::left
            << std::setw(12)  << "REG"
            << " | "
            << std::setw(12) << "BEFORE"
            << " | "
            << std::setw(12) << "AFTER"
            << '\n';

        for(int r = 0; r < 32; ++r)
        {
            std::cerr
                << std::left
                << std::setw(6) << reg_name(r)
                << std::setw(6) << std::format("(0x{})", r)
                << " | "
                << std::right
                << std::setw(12) << std::format("0x{:08x}", e.before.regs[r])
                << " | "
                << std::setw(12) << std::format("0x{:08x}", e.after.regs[r])
                << '\n';
        }

        std::cerr << "\n";
    }
}

void CPU::step()
{
    if(halted)
        return;

    auto instruction = tryFetch();

    if(!instruction)
    {
        fatal("Cannot fetch it.");
        return;
    }
    
    uint8_t opcode = instruction.value() & 0x7F;

    trace[trace_pos].pc = state.pc;
    trace[trace_pos].instruction = instruction.value();
    trace[trace_pos].before = state;
    trace[trace_pos].whatsDone = std::format("OPCODE = 0x{:x}", opcode);
    
    switch(static_cast<OpcodeType>(opcode))
    {
        case OpcodeType::R:
            resolve_R(instruction.value());
            break;
        case OpcodeType::I:
            resolve_I(instruction.value());
            break;
        case OpcodeType::L:
            resolve_L(instruction.value());
            break;
        case OpcodeType::S:
            resolve_S(instruction.value());
            break;
        case OpcodeType::B:
            resolve_B(instruction.value());
            break;
        case OpcodeType::J:
            resolve_J(instruction.value());
            break;
        case OpcodeType::JALR:
            resolve_JALR(instruction.value());
            break;
        case OpcodeType::U:
            resolve_U(instruction.value());
            break;
        case OpcodeType::AUIPC:
            resolve_AUIPC(instruction.value());
            break;
        case OpcodeType::SYSTEM:
            resolve_SYSTEM(instruction.value());
            break;
        default:
            break;
    }

    ensureRegZero();

    trace[trace_pos].after = state;
    trace_pos = (trace_pos + 1) % config::trace_size;
}

void CPU::resolve_R(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t rs2 = (instruction >> 20) & 0x1F;
    uint32_t funct7 = instruction >> 25;

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-R | funct3 = 0x{:x} | funct7 = 0x{:x} | rs1 = {} | rs2 = {}\n",
        funct3,
        funct7,
        reg_name(rs1),
        reg_name(rs2)
    );

    auto op = [&](std::string_view name) {
        trace[trace_pos].whatsDone += std::format(
            "{} {}, {}, {}",
            name,
            reg_name(rd),
            reg_name(rs1),
            reg_name(rs2)
        );
    };

    switch(funct3)
    {
        case 0b000:
            if(funct7 == 0b0100000)
            {
                state.regs[rd] = state.regs[rs1] - state.regs[rs2];
                op("sub");
            }
            else
            {
                state.regs[rd] = state.regs[rs1] + state.regs[rs2];
                op("add");
            }
            break;

        case 0b001:
            state.regs[rd] = state.regs[rs1] << (state.regs[rs2] & 0x1F);
            op("sll");
            break;

        case 0b010: {
            int32_t r1 = static_cast<int32_t>(state.regs[rs1]);
            int32_t r2 = static_cast<int32_t>(state.regs[rs2]);
            state.regs[rd] = r1 < r2 ? 1 : 0;

            op("slt");
            break;
        }

        case 0b011:
            state.regs[rd] = state.regs[rs1] < state.regs[rs2] ? 1 : 0;
            op("sltu");
            break;

        case 0b100:
            state.regs[rd] = state.regs[rs1] ^ state.regs[rs2];
            op("xor");
            break;

        case 0b101:{
            if(funct7 == 0b0100000)
            {
                int32_t value = static_cast<int32_t>(state.regs[rs1]);
                state.regs[rd] = value >> (state.regs[rs2] & 0x1F);
                op("sra");
            }
            else
            {
                state.regs[rd] = state.regs[rs1] >> (state.regs[rs2] & 0x1F);
                op("srl");
            }
            break;
        }

        case 0b110:
            state.regs[rd] = state.regs[rs1] | state.regs[rs2];
            op("or");
            break;

        case 0b111:
            state.regs[rd] = state.regs[rs1] & state.regs[rs2];
            op("and");
            break;

        default:
            op("?");
            fatal("Cannot decode it.");
            return;
    }

    state.pc += 4;
}

void CPU::resolve_I(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    int32_t imm = sign_extend(instruction >> 20, 12);
    uint32_t shamt = imm & 0x1F;

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-I | funct3 = 0x{:x} | imm = {} | rs1 = {} | shamt = 0x{:05x}\n",
        funct3,
        imm,
        reg_name(rs1),
        shamt
    );

    auto op_i = [&](std::string_view name) {
        trace[trace_pos].whatsDone += std::format(
            "{} {}, {}, {}",
            name,
            reg_name(rd),
            reg_name(rs1),
            imm
        );
    };

    switch(funct3)
    {
        case 0b000:
            state.regs[rd] = state.regs[rs1] + imm;
            op_i("addi");
            break;

        case 0b001:
            shamt = imm & 0x1F;
            state.regs[rd] = state.regs[rs1] << shamt;
            op_i("slli");
            break;

        case 0b010: {
            int32_t r1 = static_cast<int32_t>(state.regs[rs1]);
            state.regs[rd] = r1 < imm ? 1 : 0;
            op_i("slti");
            break;
        }

        case 0b011:
            state.regs[rd] = state.regs[rs1] < static_cast<uint32_t>(imm) ? 1 : 0;
            op_i("sltiu");
            break;

        case 0b100:
            state.regs[rd] = state.regs[rs1] ^ imm;
            op_i("xori");
            break;

        case 0b101: {
            uint32_t shamt = imm & 0x1F;
            uint32_t funct7 = instruction >> 25;

            if(funct7 == 0x20)
            {
                int32_t value = static_cast<int32_t>(state.regs[rs1]);
                state.regs[rd] = value >> shamt;

                op_i("srai");
            }
            else
            {
                state.regs[rd] = state.regs[rs1] >> shamt;

                op_i("srli");
            }
            break;
        }

        case 0b110:
            state.regs[rd] = state.regs[rs1] | imm;
            op_i("ori");
            break;

        case 0b111:
            state.regs[rd] = state.regs[rs1] & imm;
            op_i("andi");
            break;

        default:
            op_i("?");
            fatal("Cannot decode it.");
            return;
    }

    state.pc += 4;
}

void CPU::resolve_L(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    int32_t imm = instruction >> 20;
    uint32_t address = state.regs[rs1] + sign_extend(imm, 12);

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-L | funct3 = 0x{:x} | imm = {} | rs1 = {} | rd = {} | address = 0x{:x}\n",
        funct3,
        imm,
        reg_name(rs1),
        reg_name(rd),
        address
    );

    auto op_l = [&](std::string_view name) {
        trace[trace_pos].whatsDone += std::format(
            "{} {}, {}({})",
            name,
            reg_name(rd),
            imm,
            reg_name(rs1)
        );
    };

    switch(funct3)
    {
        case 0b000: {
            MemoryReadResult<uint8_t> result = memory.read8(address);  

            op_l("lb");     
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }
            
            if(rd != 0)
                state.regs[rd] = sign_extend(result.value, 8);

            break;
        }

        case 0b001: {
            MemoryReadResult<uint16_t> result = memory.read16(address);   

            op_l("lh");         
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }

            if(rd != 0)
                state.regs[rd] = sign_extend(result.value, 16);

            break;
        }

        case 0b010: {
            MemoryReadResult<uint32_t> result = memory.read32(address); 

            op_l("lw");           
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }

            if(rd != 0)
                state.regs[rd] = result.value;

            break;
        }

        case 0b100:{
            MemoryReadResult<uint8_t> result = memory.read8(address);     

            op_l("lbu");       
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }

            if(rd != 0)
                state.regs[rd] = result.value;

            break;
        }

        case 0b101:{
            MemoryReadResult<uint16_t> result = memory.read16(address);     

            op_l("lhu");                 
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }

            if(rd != 0)
                state.regs[rd] = result.value;

            break;
        }

        default:
            op_l("?");
            fatal("Cannot decode it.");
            return;
    }

    state.pc += 4;
}

void CPU::resolve_S(uint32_t instruction)
{
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t rs2 = (instruction >> 20) & 0x1F;
    int32_t imm = ((instruction >> 7) & 0x1F) | ((instruction >> 25) << 5);

    uint32_t address = state.regs[rs1] + sign_extend(imm, 12);

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-S | funct3 = 0x{:x} | imm = {} | rs1 = {} | rs2 = {} | address = 0x{:x}\n",
        funct3,
        imm,
        reg_name(rs1),
        reg_name(rs2),
        address
    );

    auto op_s = [&](std::string_view name) {
        trace[trace_pos].whatsDone += std::format(
            "{} {}, {}({})",
            name,
            reg_name(rs2),
            imm,
            reg_name(rs1)
        );
    };

    switch(funct3)
    {
        case 0b000:
            op_s("sb");
            if(memory.write8(address, state.regs[rs2]) != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }
            break;
            
        case 0b001:
            op_s("sh");
            if(memory.write16(address, state.regs[rs2]) != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }
            break;

        case 0b010:
            op_s("sw");
            if(memory.write32(address, state.regs[rs2]) != MemoryAccessResult::OK)
            {
                fatal("MemoryAccessResult::ACESS_FAULT");
                return;
            }
            break;

        default:
            op_s("?");
            fatal("Cannot decode it.");
            return;
    }

    state.pc += 4;
}

void CPU::resolve_B(uint32_t instruction)
{
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t rs2 = (instruction >> 20) & 0x1F;
    uint32_t imm = (((instruction >> 8) & 0xF) << 1) |
        (((instruction >> 7) & 0b1) << 11) |
        ((instruction >> 25 & 0x3F) << 5) |
        ((instruction >> 31) << 12);

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-B | funct3 = 0x{:x} | rs1 = {} | rs2 = {} | offset = 0x{:x}\n",
        funct3,
        reg_name(rs1),
        reg_name(rs2),
        imm
    );

    auto op_b = [&](std::string_view name) {
        trace[trace_pos].whatsDone += std::format(
            "{} {}, {}, 0x{:x}",
            name,
            reg_name(rs1),
            reg_name(rs2),
            imm
        );
    };
    
    bool cond = false;
    switch(funct3)
    {
        case 0b000:
            op_b("beq");
            cond = state.regs[rs1] == state.regs[rs2];
            break;

        case 0b001:
            op_b("bne");
            cond = state.regs[rs1] != state.regs[rs2];
            break;

        case 0b100: {
            op_b("blt");
            int32_t r1 = static_cast<int32_t>(state.regs[rs1]);
            int32_t r2 = static_cast<int32_t>(state.regs[rs2]);
            cond = r1 < r2;
            break;
        }

        case 0b101: {
            op_b("bge");
            int32_t r1 = static_cast<int32_t>(state.regs[rs1]);
            int32_t r2 = static_cast<int32_t>(state.regs[rs2]);
            cond = r1 >= r2;
            break;
        }

        case 0b110:
            op_b("bltu");
            cond = state.regs[rs1] < state.regs[rs2];
            break;

        case 0b111:
            op_b("bgeu");
            cond = state.regs[rs1] >= state.regs[rs2];
            break;

        default:
            op_b("?");
            fatal("Cannot decode it.");
            return;
    }
    
    if(cond)
    {
        state.pc += sign_extend(imm, 13);
        trace[trace_pos].whatsDone += "\n\tBRANCHED!";
    }
    else
    {
        state.pc += 4;
    }
}

void CPU::resolve_J(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t imm =
        (((instruction >> 31) & 0x1)   << 20) |
        (((instruction >> 21) & 0x3FF) << 1)  |
        (((instruction >> 20) & 0x1)   << 11) |
        (((instruction >> 12) & 0xFF)  << 12);
    int32_t offset = sign_extend(imm, 21);

    state.regs[rd] = state.pc + 4;
    state.pc += offset;

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-J | rd = {} | offset = {} \njal {}, offset = {:+}",
        reg_name(rd),
        offset,
        reg_name(rd),
        offset
    );
}

void CPU::resolve_JALR(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    int32_t imm = sign_extend(instruction >> 20, 12);

    state.regs[rd] = state.pc + 4;
    state.pc = (state.regs[rs1] + imm) & ~1u;

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-JALR | rd = {} | rs1 = {} | imm = {} | Dest_PC = 0x{:x}\n",
        reg_name(rd),
        reg_name(rs1),
        imm,
        state.pc
    );
}

void CPU::resolve_U(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    uint32_t imm = instruction & 0xFFFFF000;
    state.regs[rd] = imm;

    state.pc += 4;

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-U | rd = {} | imm = 0x{:x}\nlui rd, 0x{:x}",
        reg_name(rd),
        imm,
        imm
    );
}

void CPU::resolve_AUIPC(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    uint32_t imm = instruction & 0xFFFFF000;
    state.regs[rd] = state.pc + imm;

    state.pc += 4;

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-AUIPC | rd = {} | imm = 0x{:x}\n",
        reg_name(rd),
        imm
    );
}

void CPU::resolve_SYSTEM(uint32_t instruction)
{
    uint32_t imm = instruction >> 20;
    uint32_t funct3 = (instruction >> 12) & 0x7;

    trace[trace_pos].whatsDone += std::format(
        " | TYPE-SYSTEM | funct3 = 0x{:03x} | imm = 0x{:x}\n",
        funct3,
        imm
    );

    auto op_system = [&](std::string_view name) {
        trace[trace_pos].whatsDone += std::format(
            "{}",
            name
        );
    };

    if(funct3 == 0b000)
    {
        switch(imm)
        {
            case 0x001:
                op_system("ebreak");

                std::cout << "[EBREAK]" << std::endl;
                dump_trace();
                memory.dump();    

                state.pc += 4;
                halted = true;
                return;

            case 0x000:
                op_system("ecall");
                std::cout << "[ECALL]" << std::endl;

                state.pc += 4;
                return;

            default:
                op_system("?");
                fatal("Cannot decode it.");
                return;
        }
    }

    op_system("?");
    fatal("Cannot decode it.");
}
