#include <cstdint>
#include <array>

struct CPU {
    // 32 целочисленных регистра по 32 бита
    std::array<uint32_t, 32> regs{};
    std::array<uint32_t, 32> fregs{};

    // Program Counter
    uint32_t pc = 0;
};

void execute_add(CPU& cpu,
                 uint32_t rd,
                 uint32_t rs1,
                 uint32_t rs2)
{
    cpu.regs[rd] = cpu.regs[rs1] + cpu.regs[rs2];

    cpu.regs[0] = 0;
    cpu.pc += 4;
}