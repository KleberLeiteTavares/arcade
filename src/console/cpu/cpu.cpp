#include "console/cpu/cpu.hpp"

#include "console/bus/bus.hpp"

#include <vector>
#include <cstdint>

// TODO: put it in other local
#include <cstdio>
#include <iostream>
#include <iomanip>

// TODO: implement it
void CPU::fatal()
{
    pc = FATAL_HANDLER;
}

// TODO: put it in other local
void CPU::debug_dump()
{
    for(int i = 0; i < 32; ++i)
    {
        std::cout
            << "x" << std::dec << i
            << " = 0x"
            << std::hex << std::setw(8)
            << std::setfill('0')
            << regs[i]
            << '\n';
    }

    std::cout << "pc = 0x"
              << std::hex << std::setw(8)
              << std::setfill('0')
              << pc
              << '\n';
}

uint32_t CPU::hz()
{
    return m_hz;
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

CPU::CPU(uint32_t hz, Bus* bus, std::vector<uint32_t> code)
    : m_hz(hz),
      bus(bus),
      code(code)
{
    // Clear regs
    for(int i = 0; i < 32; i++)
        regs[i] = 0;
}

void CPU::step()
{
    if(pc / 4 >= code.size())
    {
        fatal();
        return;
    }

    uint32_t instruction = code[pc / 4];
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

    regs[0] = 0;
}

void CPU::resolve_R(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        pc += 4;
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
                regs[rd] = regs[rs1] - regs[rs2];
            else
                regs[rd] = regs[rs1] + regs[rs2];
            break;

        case 0b001:
            regs[rd] = regs[rs1] << (regs[rs2] & 0x1F);
            break;

        case 0b010: {
            int32_t r1 = regs[rs1];
            int32_t r2 = regs[rs2];
            regs[rd] = r1 < r2 ? 1 : 0;
            break;
        }

        case 0b011:
            regs[rd] = regs[rs1] < regs[rs2] ? 1 : 0;
            break;

        case 0b100:
            regs[rd] = regs[rs1] ^ regs[rs2];
            break;

        case 0b101:{
            if(funct7 == 0b0100000)
            {
                int32_t value = static_cast<int32_t>(regs[rs1]);
                regs[rd] = value >> (regs[rs2] & 0x1F);
            }
            else
            {
                regs[rd] = regs[rs1] >> (regs[rs2] & 0x1F);
            }
            break;
        }

        case 0b110:
            regs[rd] = regs[rs1] | regs[rs2];
            break;

        case 0b111:
            regs[rd] = regs[rs1] & regs[rs2];
            break;

        default:
            fatal();
            return;
    }

    pc += 4;
}

void CPU::resolve_I(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        pc += 4;
        return;
    }

    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    int32_t imm = sign_extend(instruction >> 20, 12);

    switch(funct3)
    {
        case 0b000:
            regs[rd] = regs[rs1] + imm;
            break;

        case 0b001: {
            uint32_t shamt = imm & 0x1F;
            regs[rd] = regs[rs1] << shamt;
            break;
        }

        case 0b010: {
            int32_t r1 = regs[rs1];
            int32_t simm = imm;
            regs[rd] = r1 < simm ? 1 : 0;
            break;
        }

        case 0b011:
            regs[rd] = regs[rs1] < imm ? 1 : 0;
            break;

        case 0b100:
            regs[rd] = regs[rs1] ^ imm;
            break;

        case 0b101: {
            uint32_t shamt = imm & 0x1F;
            uint32_t funct7 = instruction >> 25;
            if(funct7 == 0x20)
            {
                int32_t value = static_cast<int32_t>(regs[rs1]);
                regs[rd] = value >> shamt;
            }
            else
            {
                regs[rd] = regs[rs1] >> shamt;
            }
            break;
        }

        case 0b110:
            regs[rd] = regs[rs1] | imm;
            break;

        case 0b111:
            regs[rd] = regs[rs1] & imm;
            break;

        default:
            fatal();
            return;
    }

    pc += 4;
}

void CPU::resolve_L(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t imm = instruction >> 20;

    uint32_t adress = regs[rs1] + sign_extend(imm, 12);
    switch(funct3)
    {
        case 0b000: {
            BusResult<uint8_t> result = bus->read8(adress);         
            
            if(result.status != BusStatus::OK)
            {
                fatal();
                return;
            }
            
            if(rd != 0)
                regs[rd] = sign_extend(result.value, 8);

            break;
        }

        case 0b001: {
            BusResult<uint16_t> result = bus->read16(adress);            
            
            if(result.status != BusStatus::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                regs[rd] = sign_extend(result.value, 16);

            break;
        }

        case 0b010: {
            BusResult<uint32_t> result = bus->read32(adress);            
            
            if(result.status != BusStatus::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                regs[rd] = result.value;

            break;
        }

        case 0b100:{
            BusResult<uint8_t> result = bus->read8(adress);            
            
            if(result.status != BusStatus::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                regs[rd] = result.value;

            break;
        }

        case 0b101:{
            BusResult<uint16_t> result = bus->read16(adress);            
            
            if(result.status != BusStatus::OK)
            {
                fatal();
                return;
            }

            if(rd != 0)
                regs[rd] = result.value;

            break;
        }

        default:
            fatal();
            return;
    }

    pc += 4;
}

void CPU::resolve_S(uint32_t instruction)
{
    uint32_t funct3 = (instruction >> 12) & 0x7;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t rs2 = (instruction >> 20) & 0x1F;
    uint32_t imm = ((instruction >> 7) & 0x1F) | ((instruction >> 25) << 5);

    uint32_t adress = regs[rs1] + sign_extend(imm, 12);

    switch(funct3)
    {
        case 0b000:
            if(bus->write8(adress, regs[rs2]) != BusStatus::OK)
            {
                fatal();
                return;
            }
            break;
            
        case 0b001:
            if(bus->write16(adress, regs[rs2]) != BusStatus::OK)
            {
                fatal();
                return;
            }
            break;

        case 0b010:
            if(bus->write32(adress, regs[rs2]) != BusStatus::OK)
            {
                fatal();
                return;
            }
            break;

        default:
            fatal();
            return;
    }

    pc += 4;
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
            cond = regs[rs1] == regs[rs2];
            break;

        case 0b001:
            cond = regs[rs1] != regs[rs2];
            break;

        case 0b100: {
            int32_t r1 = static_cast<int32_t>(regs[rs1]);
            int32_t r2 = static_cast<int32_t>(regs[rs2]);
            cond = r1 < r2;
            break;
        }

        case 0b101: {
            int32_t r1 = static_cast<int32_t>(regs[rs1]);
            int32_t r2 = static_cast<int32_t>(regs[rs2]);
            cond = r1 >= r2;
            break;
        }

        case 0b110:
            cond = regs[rs1] < regs[rs2];
            break;

        case 0b111:
            cond = regs[rs1] >= regs[rs2];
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

        pc += sign_extend(imm, 13);
    }
    else
    {
        pc += 4;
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
        regs[rd] = pc + 4;

    pc += sign_extend(imm, 21);
}

void CPU::resolve_JALR(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;
    uint32_t rs1 = (instruction >> 15) & 0x1F;
    uint32_t imm = sign_extend(instruction >> 20, 12);

    if(rd != 0)
        regs[rd] = pc + 4;

    pc = (regs[rs1] + imm) & ~1u;
}

void CPU::resolve_U(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        pc += 4;
        return;
    }

    uint32_t imm = instruction & 0xFFFFF000;
    regs[rd] = imm;

    pc += 4;
}

void CPU::resolve_AUIPC(uint32_t instruction)
{
    uint32_t rd = (instruction >> 7) & 0x1F;

    if(rd == 0)
    {
        pc += 4;
        return;
    }

    uint32_t imm = instruction & 0xFFFFF000;
    regs[rd] = pc + imm;

    pc += 4;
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
                debug_dump();
                pc += 4;
                return;

            case 0x000:
                pc += 4;
                return;

            default:
                fatal();
                return;
        }
    }

    fatal();
}
