#pragma once

#include <cstdint>

struct DecodedInstruction {
    uint32_t opcode;
    uint32_t rd;
    uint32_t rs1;
    uint32_t rs2;
    uint32_t funct3;
    uint32_t funct7;

    int32_t imm_i;
    int32_t imm_s;
    int32_t imm_b;
    uint32_t imm_u;
    int32_t imm_j;
};

DecodedInstruction decode(uint32_t instr);