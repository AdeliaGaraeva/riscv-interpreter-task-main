#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct LoadedELF {
    std::vector<uint8_t> memory;
    uint32_t entry_point = 0;
    uint32_t memory_base = 0;
    uint32_t global_pointer = 0;
    bool has_global_pointer = false;
};

LoadedELF load_elf(const std::string& filename);