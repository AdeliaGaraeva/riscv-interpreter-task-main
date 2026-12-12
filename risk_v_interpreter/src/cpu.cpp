#include "cpu.h"
#include "decoder.h"

#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>

static float bits_to_float(uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

static uint32_t float_to_bits(float value) {
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static uint32_t load_unsigned(const CPU& cpu, uint32_t address, uint32_t size) {
    uint32_t index = memory_index(cpu, address, size);
    uint32_t value = 0;
    for (uint32_t i = 0; i < size; ++i) {
        value |= static_cast<uint32_t>(cpu.memory[index + i]) << (8 * i);
    }
    return value;
}


static void store_value(CPU& cpu, uint32_t address, uint32_t size, uint32_t value) {
    uint32_t index = memory_index(cpu, address, size);
    for (uint32_t i = 0; i < size; ++i) {
        cpu.memory[index + i] = static_cast<uint8_t>((value >> (8 * i)) & 0xFF);
    }
}



uint32_t sign_extend(uint32_t value, uint32_t bits) {
    uint32_t sign_bit = 1u << (bits - 1);
    if (value & sign_bit) {
        int64_t signed_value = static_cast<int64_t>(value) - (1LL << bits);
        return static_cast<uint32_t>(signed_value);
    }
    return value;
}



static int64_t signed_value(uint32_t value) {
    if (value & 0x80000000u) {
        return static_cast<int64_t>(value) - (1LL << 32);
    }
    return value;
}

static void handle_ecall(CPU& cpu) {
    uint32_t syscall_number = cpu.regs[17];
    uint32_t arg0 = cpu.regs[10];
    uint32_t arg1 = cpu.regs[11];
    uint32_t arg2 = cpu.regs[12];

    switch (syscall_number) {
        case 93: { // exit
            cpu.exit_code = static_cast<int32_t>(arg0);
            cpu.halted = true;
            break;
        }
        case 64: { // write
            uint32_t fd = arg0;
            uint32_t address = arg1;
            uint32_t count = arg2;

            if (fd != 1 && fd != 2) {
                cpu.regs[10] = static_cast<uint32_t>(-1);
                break;
            }

            uint32_t index = memory_index(cpu, address, count);
            std::ostream& output = (fd == 1) ? std::cout : std::cerr;
            output.write( reinterpret_cast<const char*>(cpu.memory.data() + index), static_cast<std::streamsize>(count));
            cpu.regs[10] = count;
            break;
        }
        case 63: { // read
            uint32_t fd = arg0;
            uint32_t address = arg1;
            uint32_t count = arg2;
            if (fd != 0) {
                cpu.regs[10] = static_cast<uint32_t>(-1);
                break;
            }
            uint32_t index = memory_index(cpu, address, count);
            std::cin.read(reinterpret_cast<char*>(cpu.memory.data() + index), static_cast<std::streamsize>(count));
            cpu.regs[10] = static_cast<uint32_t>(std::cin.gcount());
            break;
        }

        default:
            throw std::runtime_error("Unsupported syscall");
    }
}

static uint32_t execute_m_extension( uint32_t a, uint32_t b, uint32_t funct3) {
    int64_t signed_a = signed_value(a);
    int64_t signed_b = signed_value(b);
    switch (funct3) {
        case 0x0: { // MUL
            uint64_t result = uint64_t(a) * uint64_t(b);
            return static_cast<uint32_t>(result);
        }
        case 0x1: { // MULH
            int64_t result = signed_a * signed_b;
            return static_cast<uint32_t>(static_cast<uint64_t>(result) >> 32);
        }
        case 0x2: { // MULHSU
            int64_t result = signed_a * static_cast<int64_t>(b);
            return static_cast<uint32_t>( static_cast<uint64_t>(result) >> 32);
        }
        case 0x3: { // MULHU
            uint64_t result = uint64_t(a) * uint64_t(b);
            return static_cast<uint32_t>(result >> 32);
        }
        case 0x4: { // DIV
            if (b == 0) {
                return 0xFFFFFFFFu;
            }
            return static_cast<uint32_t>(signed_a / signed_b);
        }
        case 0x5: { // DIVU
            if (b == 0) {
                return 0xFFFFFFFFu;
            }
            return a / b;
        }
        case 0x6: { // REM
            if (b == 0) {
                return a;
            }
            return static_cast<uint32_t>(signed_a % signed_b);
        }
        case 0x7: { // REMU
            if (b == 0) {
                return a;
            }
            return a % b;
        }
        default:
            throw std::runtime_error("Unknown M-extension funct3");
    }
}

void execute_instruction(CPU& cpu, const DecodedInstruction& instr, uint32_t current_pc) {
    switch (instr.opcode) {
        case 0x33: { 
            uint32_t a = cpu.regs[instr.rs1];
            uint32_t b = cpu.regs[instr.rs2];
            uint32_t result = 0;

            if (instr.funct7 == 0x01) {
                result = execute_m_extension(a, b, instr.funct3);
            }
            else {
                switch (instr.funct3) {
                    case 0x0: // ADD / SUB
                        if (instr.funct7 == 0x00) {
                            result = a + b;
                        }
                        else if (instr.funct7 == 0x20) {
                            result = a - b;
                        }

                        break;

                    case 0x1: // SLL
                        if (instr.funct7 != 0x00)
                            throw std::runtime_error("Invalid SLL");
                        result = a << (b & 0x1F);
                        break;

                    case 0x2: // SLT
                        if (instr.funct7 != 0x00)
                            throw std::runtime_error("Invalid SLT");
                        result = signed_value(a) < signed_value(b) ? 1 : 0;
                        break;

                    case 0x3: // SLTU
                        if (instr.funct7 != 0x00)
                            throw std::runtime_error("Invalid SLTU");
                        result = a < b ? 1 : 0;
                        break;

                    case 0x4: // XOR / XNOR / PACK
                        if (instr.funct7 == 0x00) {
                            result = a ^ b;
                        }
                        else if (instr.funct7 == 0x20) {
                            result = ~(a ^ b);
                        }
                        else if (instr.funct7 == 0x04) {
                            result = (a & 0xFFFF) | ((b & 0xFFFF) << 16);
                        }
                        else {
                            throw std::runtime_error("Invalid XOR/XNOR/PACK");
                        }
                        break;

                    case 0x5: // SRL / SRA
                        if (instr.funct7 == 0x00) {
                            result = a >> (b & 0x1F);
                        }
                        else if (instr.funct7 == 0x20) {
                            result = static_cast<uint32_t>(signed_value(a) >> (b & 0x1F));
                        }
                        else {
                            throw std::runtime_error("Invalid SRL/SRA");
                        }
                        break;

                    case 0x6: // OR / ORN
                        if (instr.funct7 == 0x00) {
                            result = a | b;
                        }
                        else if (instr.funct7 == 0x20) {
                            result = a | ~b;
                        }
                        else {
                            throw std::runtime_error("Invalid OR/ORN");
                        }
                        break;

                    case 0x7: // AND / ANDN
                        if (instr.funct7 == 0x00) {
                            result = a & b;
                        }
                        else if (instr.funct7 == 0x20) {
                            result = a & ~b;
                        }
                        else {
                            throw std::runtime_error("Invalid AND/ANDN");
                        }
                        break;

                    default:
                        throw std::runtime_error("Unsupported instruction");
                }
            }

            if (instr.rd != 0) {
                cpu.regs[instr.rd] = result;
            }

            break;
        }

        case 0x63: {
            bool should_branch = false;
            switch (instr.funct3) {
                case 0x0: // BEQ
                    should_branch = cpu.regs[instr.rs1] == cpu.regs[instr.rs2];
                    break;
                case 0x1: // BNE
                    should_branch = cpu.regs[instr.rs1] != cpu.regs[instr.rs2];
                    break;
                case 0x4: // BLT (signed)
                    should_branch = signed_value(cpu.regs[instr.rs1]) < signed_value(cpu.regs[instr.rs2]);
                    break;
                case 0x5: // BGE (signed)
                    should_branch = signed_value(cpu.regs[instr.rs1]) >= signed_value(cpu.regs[instr.rs2]);
                    break;
                case 0x6: // BLTU (unsigned)
                    should_branch = cpu.regs[instr.rs1] < cpu.regs[instr.rs2];
                    break;
                case 0x7: // BGEU (unsigned)
                    should_branch = cpu.regs[instr.rs1] >= cpu.regs[instr.rs2];
                    break;
                default:
                    throw std::runtime_error("Unsupported instruction");
            }

            if (should_branch) {
                cpu.pc = current_pc + instr.imm_b;
            }

            break;
        }
        case 0x03: {
            uint32_t address = cpu.regs[instr.rs1] + static_cast<uint32_t>(instr.imm_i);
            uint32_t value = 0;
            switch (instr.funct3) {
                case 0x0: // LB
                    value = load_unsigned(cpu, address, 1);
                    value = sign_extend(value, 8);
                    break;
                case 0x1: // LH
                    value = load_unsigned(cpu, address, 2);
                    value = sign_extend(value, 16);
                    break;
                case 0x2: // LW
                    value = load_unsigned(cpu, address, 4);
                    break;
                case 0x4: // LBU
                    value = load_unsigned(cpu, address, 1);
                    break;
                case 0x5: // LHU
                    value = load_unsigned(cpu, address, 2);
                    break;
                default:
                    throw std::runtime_error("Unsupported instruction");
            }
            cpu.regs[instr.rd] = value;
            cpu.regs[0] = 0;

            break;
        }

        case 0x23: {
            uint32_t address = cpu.regs[instr.rs1] + static_cast<uint32_t>(instr.imm_s);
            uint32_t value = cpu.regs[instr.rs2];

            switch (instr.funct3) {
                case 0x0: // SB
                    store_value(cpu, address, 1, value);
                    break;
                case 0x1: // SH
                    store_value(cpu, address, 2, value);
                    break;
                case 0x2: // SW
                    store_value(cpu, address, 4, value);
                    break;
                default:
                    throw std::runtime_error("Unsupported instruction");
            }
            break;
        }


        case 0x13: { 
            uint32_t rs1 = cpu.regs[instr.rs1];
            uint32_t imm = static_cast<uint32_t>(instr.imm_i);
            uint32_t result = 0;
            switch (instr.funct3) {
                case 0x0: // ADDI
                    result = rs1 + imm;
                    break;
                case 0x2: // SLTI
                    result = signed_value(rs1) < instr.imm_i ? 1 : 0;
                    break;
                case 0x3: // SLTIU
                    result = rs1 < imm ? 1 : 0;
                    break;
                case 0x4: // XORI
                    result = rs1 ^ imm;
                    break;
                case 0x6: // ORI
                    result = rs1 | imm;
                    break;
                case 0x7: // ANDI
                    result = rs1 & imm;
                    break;
                case 0x1: 
                    if (instr.funct7 == 0x00) {
                        // SLLI
                        result = rs1 << instr.rs2;
                    }
                    else if (instr.funct7 == 0x30 && instr.rs2 == 0x04) {
                        // SEXT.B
                        result = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(rs1 & 0xFF)));
                    }
                    else if (instr.funct7 == 0x30 && instr.rs2 == 0x05) {
                        // SEXT.H
                        result = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(rs1 & 0xFFFF)));
                    }
                    else {
                        throw std::runtime_error("Invalid encoding");
                    }
                    break;

                case 0x5: // SRLI / SRAI
                    if (instr.funct7 == 0x00) {
                        result = rs1 >> instr.rs2;
                    }
                    else if (instr.funct7 == 0x20) {
                        result = static_cast<uint32_t>(signed_value(rs1) >> instr.rs2);
                    }
                    else {
                        throw std::runtime_error("Invalid encoding");
                    }
                    break;

                default:
                    throw std::runtime_error("Unsupported instruction");
            }
            if (instr.rd != 0) {
                cpu.regs[instr.rd] = result;
            }
            break;
        }
        case 0x37: {// LUI
            if (instr.rd != 0) {
                cpu.regs[instr.rd] = instr.imm_u;
            }
            break;
        }
        case 0x17: { // AUIPC
            uint32_t result = current_pc + instr.imm_u;
            if (instr.rd != 0) {
                cpu.regs[instr.rd] = result;
            }
            break;
        }
        case 0x6F: { // JAL
            uint32_t return_address = current_pc + 4;
            uint32_t target = current_pc + static_cast<uint32_t>(instr.imm_j);
            if (instr.rd != 0) {
                cpu.regs[instr.rd] = return_address;
            }
            cpu.pc = target;
            break;
        }
        case 0x67: { // JALR
            if (instr.funct3 != 0) {
                throw std::runtime_error("Error");
            }
            uint32_t target = (cpu.regs[instr.rs1] + static_cast<uint32_t>(instr.imm_i)) & ~1u;
            if (instr.rd != 0) {
                cpu.regs[instr.rd] = current_pc + 4;
            }
            cpu.pc = target;
            break;
        }
        case 0x73: { // SYSTEM
            handle_ecall(cpu);
            break;
        }
        case 0x07: { // FLW 
            if (instr.funct3 != 0x2) {
                throw std::runtime_error("Unsupported instruction");
            }
            uint32_t address = cpu.regs[instr.rs1] + static_cast<uint32_t>(instr.imm_i);
            cpu.fregs[instr.rd] = load_unsigned(cpu, address, 4);
            break;
        }
        case 0x53: { // RV32F 
            float a = bits_to_float(cpu.fregs[instr.rs1]);
            float b = bits_to_float(cpu.fregs[instr.rs2]);
            switch (instr.funct7) {
                case 0x00: { // FADD.S
                    cpu.fregs[instr.rd] = float_to_bits(a + b);
                    break;
                }
                case 0x04: { // FSUB.S
                    cpu.fregs[instr.rd] = float_to_bits(a - b);
                    break;
                }
                case 0x08: { // FMUL.S
                    cpu.fregs[instr.rd] = float_to_bits(a * b);
                    break;
                }
                case 0x0C: { // FDIV.S
                    cpu.fregs[instr.rd] = float_to_bits(a / b);
                    break;
                }
                case 0x50: { // FEQ.S
                    cpu.regs[instr.rd] = (a == b) ? 1 : 0;
                    break;
                }
                case 0x68: { // FCVT.S.W
                    int32_t integer_value = static_cast<int32_t>(cpu.regs[instr.rs1]);
                    cpu.fregs[instr.rd] = float_to_bits(static_cast<float>(integer_value));
                    break;
                }
                case 0x70: { // FMV.X.W
                    cpu.regs[instr.rd] = cpu.fregs[instr.rs1];
                    break;
                }
                default:
                    throw std::runtime_error( " RV32F error");
            }
            cpu.regs[0] = 0;
            break;
        }
        default:
            throw std::runtime_error("Unknown opcode");
    }
}


uint32_t fetch_instruction(const CPU& cpu){
    return load_unsigned(cpu, cpu.pc, 4);
}

void step(CPU& cpu) {
    uint32_t current_pc = cpu.pc;
    uint32_t raw_instruction = fetch_instruction(cpu);
    DecodedInstruction decoded = decode(raw_instruction);
    cpu.pc = current_pc + 4;
    execute_instruction(cpu, decoded, current_pc);
}


uint32_t memory_index(const CPU& cpu, uint32_t address, uint32_t size) {
    uint64_t index = static_cast<uint64_t>(address) - cpu.memory_base;
    uint64_t end = index + size;
    if (end > cpu.memory.size()) {
        throw std::runtime_error("Memory access out of bounds");
    }
    return static_cast<uint32_t>(index);
}