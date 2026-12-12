#include <decoder.h>
#include <cpu.h>
DecodedInstruction decode(uint32_t instr) {
    DecodedInstruction d{};


    d.opcode = instr & 0x7F;
    d.rd     = (instr >> 7)  & 0x1F;
    d.funct3 = (instr >> 12) & 0x07;
    d.rs1    = (instr >> 15) & 0x1F;
    d.rs2    = (instr >> 20) & 0x1F;
    d.funct7 = (instr >> 25) & 0x7F;


    d.imm_i = sign_extend(instr >> 20, 12);


    uint32_t s = ((instr >> 25) << 5) | ((instr >> 7) & 0x1F);
    d.imm_s = sign_extend(s, 12);


    uint32_t b = (((instr >> 31) & 1) << 12) | (((instr >> 25) & 0x3F) << 5) | (((instr >> 8) & 0xF) << 1) | (((instr >> 7) & 1) << 11);
    d.imm_b = sign_extend(b, 13);


    d.imm_u = instr & 0xFFFFF000;


    uint32_t j = (((instr >> 31) & 1) << 20) | (((instr >> 21) & 0x3FF) << 1) | (((instr >> 20) & 1) << 11) | (((instr >> 12) & 0xFF) << 12);
    d.imm_j = sign_extend(j, 21);

    return d;
}