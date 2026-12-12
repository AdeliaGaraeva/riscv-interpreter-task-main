#include "elf_loader.h"
#include <elf.h>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

Elf32_Shdr read_section_header(const std::vector<uint8_t>& bytes, const Elf32_Ehdr& header, uint32_t index) {
    uint64_t offset = static_cast<uint64_t>(header.e_shoff) + static_cast<uint64_t>(index) * header.e_shentsize;
    Elf32_Shdr section{};
    std::memcpy(&section, bytes.data() + offset, sizeof(Elf32_Shdr));
    return section;
}

bool find_global_pointer(const std::vector<uint8_t>& bytes, const Elf32_Ehdr& header, uint32_t& value) {
    if (header.e_shoff == 0) return false;
    uint64_t section_count = header.e_shnum;
    if (section_count == 0) {
        Elf32_Shdr section_zero = read_section_header(bytes, header, 0);
        section_count = section_zero.sh_size;
    }
    if (section_count == 0) return false;
    for (uint64_t i = 0; i < section_count; ++i) {
        Elf32_Shdr sym_section = read_section_header(bytes, header, static_cast<uint32_t>(i));
        if (sym_section.sh_type != SHT_SYMTAB && sym_section.sh_type != SHT_DYNSYM) continue;
        Elf32_Shdr str_section = read_section_header(bytes, header, sym_section.sh_link);
        const char* strings = reinterpret_cast<const char*>(bytes.data() + str_section.sh_offset);
        uint64_t symbol_count = sym_section.sh_size / sym_section.sh_entsize;
        for (uint64_t j = 0; j < symbol_count; ++j) {
            uint64_t symbol_offset = static_cast<uint64_t>(sym_section.sh_offset) + j * sym_section.sh_entsize;
            Elf32_Sym symbol{};
            std::memcpy(&symbol, bytes.data() + symbol_offset, sizeof(Elf32_Sym));
            const char* name = strings + symbol.st_name;
            size_t remaining = str_section.sh_size - symbol.st_name;
            const char* terminator = static_cast<const char*>(std::memchr(name, '\0', remaining));
            std::string symbol_name(name, static_cast<size_t>(terminator - name));
            if (symbol_name == "__global_pointer$") {
                value = symbol.st_value;
                return true;
            }
        }
    }
    return false;
}

LoadedELF load_elf(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    Elf32_Ehdr header{};
    std::memcpy(&header, bytes.data(), sizeof(Elf32_Ehdr));

    uint64_t min_address = std::numeric_limits<uint64_t>::max();
    uint64_t max_address = 0;
    for (uint32_t i = 0; i < header.e_phnum; ++i) {
        uint64_t offset = static_cast<uint64_t>(header.e_phoff) + static_cast<uint64_t>(i) * header.e_phentsize;
        Elf32_Phdr ph{};
        std::memcpy(&ph, bytes.data() + offset, sizeof(Elf32_Phdr));
        if (ph.p_type != PT_LOAD) continue;
        uint64_t memory_end = static_cast<uint64_t>(ph.p_vaddr) + ph.p_memsz;
        min_address = std::min(min_address, static_cast<uint64_t>(ph.p_vaddr));
        max_address = std::max(max_address, memory_end);
    }

    uint64_t memory_size = max_address - min_address;
    LoadedELF result;
    result.memory_base = static_cast<uint32_t>(min_address);
    result.entry_point = header.e_entry;
    result.memory.resize(static_cast<size_t>(memory_size), 0);

    for (uint32_t i = 0; i < header.e_phnum; ++i) {
        uint64_t offset = static_cast<uint64_t>(header.e_phoff) + static_cast<uint64_t>(i) * header.e_phentsize;
        Elf32_Phdr ph{};
        std::memcpy(&ph, bytes.data() + offset, sizeof(Elf32_Phdr));
        if (ph.p_type != PT_LOAD) continue;
        uint64_t destination = static_cast<uint64_t>(ph.p_vaddr) - result.memory_base;
        if (ph.p_filesz > 0) std::copy_n(bytes.data() + ph.p_offset, ph.p_filesz, result.memory.data() + destination);
    }

    result.has_global_pointer = find_global_pointer(bytes, header, result.global_pointer);
    return result;
}
