#include "console/cpu/cpu.hpp"

#include "console/cpu/cpuState.hpp"
#include "console/cpu/cpuStats.hpp"
#include "console/memory/memory.hpp"

#include <vector>
#include <cstdint>
#include <cstring>

CPU::CPU(
    CPUStats stats,
    Memory* memory
) : m_stats(stats),
    memory(memory)
{
    for(int i = 0; i < 32; i++)
        state.regs[i] = 0;
    state.pc = 0;
}

void CPU::fatal()
{
    state.pc = FATAL_HANDLER;
}

CPUStats CPU::stats()
{
    return m_stats;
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

bool CPU::tryFetch(uint32_t* instruction)
{
    MemoryReadResult<uint32_t> result = memory->read32(state.pc);
    if(result.accessResult != MemoryAccessResult::OK)
        return false;

    *instruction = result.value;
    return true;
}

void CPU::ensureRegZero()
{
    state.regs[0] = 0;
}

void CPU::step()
{
    uint32_t instruction;
    if(!tryFetch(&instruction))
    {
        fatal();
        return;
    }
    
    uint8_t opcode = instruction & 0x7F;
    switch(static_cast<OpcodeType>(opcode))
    {
        case OpcodeType::R:
            resolve_R(instruction);
            break;
        case OpcodeType::I:
            resolve_I(instruction);
            break;
        case OpcodeType::L:
            resolve_L(instruction);
            break;
        case OpcodeType::S:
            resolve_S(instruction);
            break;
        case OpcodeType::B:
            resolve_B(instruction);
            break;
        case OpcodeType::J:
            resolve_J(instruction);
            break;
        case OpcodeType::JALR:
            resolve_JALR(instruction);
            break;
        case OpcodeType::U:
            resolve_U(instruction);
            break;
        case OpcodeType::AUIPC:
            resolve_AUIPC(instruction);
            break;
        case OpcodeType::SYSTEM:
            resolve_SYSTEM(instruction);
            break;
        default:
            fatal();
            return;
    }

    ensureRegZero();
}

void CPU::resolve_R(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        state.pc += 4;
        return;
    }

    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t rs2 = (instruction >> 20) & 0x1F;
    uint32_t funct7 = instruction >> 25;

    switch(funct3)
    {
        case 0b000:
            if(funct7 == 0b0100000)
                state.regs[rd] = state.regs[rs1] - state.regs[rs2];
            else
                state.regs[rd] = state.regs[rs1] + state.regs[rs2];
            break;

        case 0b001:
            state.regs[rd] = state.regs[rs1] << (state.regs[rs2] & 0x1F);
            break;

        case 0b010: {
            int32_t r1 = state.regs[rs1];
            int32_t r2 = state.regs[rs2];
            state.regs[rd] = r1 < r2 ? 1 : 0;
            break;
        }

        case 0b011:
            state.regs[rd] = state.regs[rs1] < state.regs[rs2] ? 1 : 0;
            break;

        case 0b100:
            state.regs[rd] = state.regs[rs1] ^ state.regs[rs2];
            break;

        case 0b101:{
            if(funct7 == 0b0100000)
            {
                int32_t value = static_cast<int32_t>(state.regs[rs1]);
                state.regs[rd] = value >> (state.regs[rs2] & 0x1F);
            }
            else
            {
                state.regs[rd] = state.regs[rs1] >> (state.regs[rs2] & 0x1F);
            }
            break;
        }

        case 0b110:
            state.regs[rd] = state.regs[rs1] | state.regs[rs2];
            break;

        case 0b111:
            state.regs[rd] = state.regs[rs1] & state.regs[rs2];
            break;

        default:
            fatal();
            return;
    }

    state.pc += 4;
}

void CPU::resolve_I(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        state.pc += 4;
        return;
    }

    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    int32_t imm = sign_extend(instruction >> 20, 12);

    switch(funct3)
    {
        case 0b000:
            state.regs[rd] = state.regs[rs1] + imm;
            break;

        case 0b001: {
            uint32_t shamt = imm & 0x1F;
            state.regs[rd] = state.regs[rs1] << shamt;
            break;
        }

        case 0b010: {
            int32_t r1 = state.regs[rs1];
            int32_t simm = imm;
            state.regs[rd] = r1 < simm ? 1 : 0;
            break;
        }

        case 0b011:
            state.regs[rd] = state.regs[rs1] < imm ? 1 : 0;
            break;

        case 0b100:
            state.regs[rd] = state.regs[rs1] ^ imm;
            break;

        case 0b101: {
            uint32_t shamt = imm & 0x1F;
            uint32_t funct7 = instruction >> 25;
            if(funct7 == 0x20)
            {
                int32_t value = static_cast<int32_t>(state.regs[rs1]);
                state.regs[rd] = value >> shamt;
            }
            else
            {
                state.regs[rd] = state.regs[rs1] >> shamt;
            }
            break;
        }

        case 0b110:
            state.regs[rd] = state.regs[rs1] | imm;
            break;

        case 0b111:
            state.regs[rd] = state.regs[rs1] & imm;
            break;

        default:
            fatal();
            return;
    }

    state.pc += 4;
}

void CPU::resolve_L(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t imm = instruction >> 20;

    uint32_t adress = state.regs[rs1] + sign_extend(imm, 12);
    switch(funct3)
    {
        case 0b000: {
            MemoryReadResult<uint8_t> result = memory->read8(adress);         
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }
            
            if(rd != 0)
                state.regs[rd] = sign_extend(result.value, 8);

            break;
        }

        case 0b001: {
            MemoryReadResult<uint16_t> result = memory->read16(adress);            
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                state.regs[rd] = sign_extend(result.value, 16);

            break;
        }

        case 0b010: {
            MemoryReadResult<uint32_t> result = memory->read32(adress);            
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                state.regs[rd] = result.value;

            break;
        }

        case 0b100:{
            MemoryReadResult<uint8_t> result = memory->read8(adress);            
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                state.regs[rd] = result.value;

            break;
        }

        case 0b101:{
            MemoryReadResult<uint16_t> result = memory->read16(adress);            
            
            if(result.accessResult != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                state.regs[rd] = result.value;

            break;
        }

        default:
            fatal();
            return;
    }

    state.pc += 4;
}

void CPU::resolve_S(uint32_t instruction)
{
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t rs2 = (instruction >> 20) & 0x1F;
    uint32_t imm = ((instruction >> 7) & 0x1F) | ((instruction >> 25) << 5);

    uint32_t adress = state.regs[rs1] + sign_extend(imm, 12);

    switch(funct3)
    {
        case 0b000:
            if(memory->write8(adress, state.regs[rs2]) != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }
            break;
            
        case 0b001:
            if(memory->write16(adress, state.regs[rs2]) != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }
            break;

        case 0b010:
            if(memory->write32(adress, state.regs[rs2]) != MemoryAccessResult::OK)
            {
                fatal();
                return;
            }
            break;

        default:
            fatal();
            return;
    }

    state.pc += 4;
}

void CPU::resolve_B(uint32_t instruction)
{
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t rs2 = (instruction >> 20) & 0x1F;
    
    bool cond = false;
    switch(funct3)
    {
        case 0b000:
            cond = state.regs[rs1] == state.regs[rs2];
            break;

        case 0b001:
            cond = state.regs[rs1] != state.regs[rs2];
            break;

        case 0b100: {
            int32_t r1 = static_cast<int32_t>(state.regs[rs1]);
            int32_t r2 = static_cast<int32_t>(state.regs[rs2]);
            cond = r1 < r2;
            break;
        }

        case 0b101: {
            int32_t r1 = static_cast<int32_t>(state.regs[rs1]);
            int32_t r2 = static_cast<int32_t>(state.regs[rs2]);
            cond = r1 >= r2;
            break;
        }

        case 0b110:
            cond = state.regs[rs1] < state.regs[rs2];
            break;

        case 0b111:
            cond = state.regs[rs1] >= state.regs[rs2];
            break;

        default:
            fatal();
    }
    
    if(cond)
    {
        uint32_t imm = (((instruction >> 8) & 0xF) << 1) |
            (((instruction >> 7) & 0b1) << 11) |
            ((instruction >> 25 & 0x3F) << 5) |
            ((instruction >> 31) << 12);

        state.pc += sign_extend(imm, 13);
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
    
    if(rd != 0)
        state.regs[rd] = state.pc + 4;

    state.pc += sign_extend(imm, 21);
}

void CPU::resolve_JALR(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t imm = sign_extend(instruction >> 20, 12);

    if(rd != 0)
        state.regs[rd] = state.pc + 4;

    state.pc = (state.regs[rs1] + imm) & ~1u;
}

void CPU::resolve_U(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        state.pc += 4;
        return;
    }

    uint32_t imm = instruction & 0xFFFFF000;
    state.regs[rd] = imm;

    state.pc += 4;
}

void CPU::resolve_AUIPC(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        state.pc += 4;
        return;
    }

    uint32_t imm = instruction & 0xFFFFF000;
    state.regs[rd] = state.pc + imm;

    state.pc += 4;
}

void CPU::resolve_SYSTEM(uint32_t instruction)
{
    uint32_t imm = instruction >> 20;
    uint32_t funct3 = (instruction >> 12) & 0x7;

    if(funct3 == 0b000)
    {
        switch(imm)
        {
            case 0x001:
                // TODO: debug;
                state.pc += 4;
                return;

            case 0x000:
                state.pc += 4;
                return;

            default:
                fatal();
                return;
        }
    }

    fatal();
}
