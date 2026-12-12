#include <iostream>
#include <exception>
#include <vector>
#include <string>
#include <cstdint>
#include <stdexcept>
#include <algorithm>
#include "cpu.h"
#include "elf_loader.h"

constexpr uint32_t STACK_SIZE = 1024 * 1024;

void write_u32(CPU& cpu, uint32_t index, uint32_t value) {
    for (uint32_t i = 0; i < 4; ++i) {
        cpu.memory[index + i] =
            static_cast<uint8_t>((value >> (8 * i)) & 0xFF);
    }
}

void initialize_stack( CPU& cpu, const std::vector<std::string>& args) {
    cpu.memory.resize(cpu.memory.size() + STACK_SIZE, 0);
    uint64_t top_address = static_cast<uint64_t>(cpu.memory_base) + cpu.memory.size();
    uint32_t cursor = static_cast<uint32_t>(top_address & ~uint64_t(15)) - cpu.memory_base;
    std::vector<uint32_t> arg_addresses(args.size());
    for (size_t i = args.size(); i > 0; --i) {
        const std::string& arg = args[i - 1];
        uint32_t required_size = static_cast<uint32_t>(arg.size() + 1);
        cursor -= required_size;
        for (size_t j = 0; j < arg.size(); ++j) {
            cpu.memory[cursor + j] =
                static_cast<uint8_t>(arg[j]);
        }
        cpu.memory[cursor + arg.size()] = 0;
        arg_addresses[i - 1] =
            cpu.memory_base + cursor;
    }
    uint32_t words = static_cast<uint32_t>(args.size()) + 2;
    uint32_t table_size = words * 4;
    cursor -= table_size;
    uint32_t sp = cursor;
    uint32_t sp_address = cpu.memory_base + sp;
    uint32_t aligned_sp_address = sp_address & ~uint32_t(15);
    sp = aligned_sp_address - cpu.memory_base;
    write_u32(cpu, sp, static_cast<uint32_t>(args.size()));
    for (size_t i = 0; i < args.size(); ++i) {
        write_u32(cpu, sp + 4 * (static_cast<uint32_t>(i) + 1), arg_addresses[i]);
    }
    write_u32(cpu, sp + 4 * (static_cast<uint32_t>(args.size()) + 1), 0);
    cpu.regs[2] = cpu.memory_base + sp;
    cpu.regs[0] = 0;
}

int main(int argc, char* argv[]) {
        LoadedELF program = load_elf(argv[1]);
        CPU cpu;
        cpu.memory = std::move(program.memory);
        cpu.memory_base = program.memory_base;
        cpu.pc = program.entry_point;
        if (program.has_global_pointer) {
            cpu.regs[3] = program.global_pointer;
        }
        std::vector<std::string> guest_args;
        for (int i = 1; i < argc; ++i) {
            guest_args.emplace_back(argv[i]);
        }
        initialize_stack(cpu, guest_args);
        while (!cpu.halted) {
            step(cpu);
        }
        return cpu.exit_code;
}

