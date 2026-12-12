
#pragma once

#include <cstdint>
#include <array>
#include <vector>

struct CPU {
    std::array<uint32_t, 32> regs{};
    std::array<uint32_t, 32> fregs{};
    uint32_t pc = 0;
    uint32_t memory_base = 0;
    std::vector<uint8_t> memory;

    bool halted = false;
    int32_t exit_code = 0;
};


uint32_t memory_index(const CPU& cpu,
                      uint32_t address,
                      uint32_t size);


struct DecodedInstruction;

void execute_instruction(CPU& cpu,
                         const DecodedInstruction& instr,
                         uint32_t current_pc);

uint32_t fetch_instruction(const CPU& cpu);
void step(CPU& cpu);
uint32_t sign_extend(uint32_t value, uint32_t bits);
