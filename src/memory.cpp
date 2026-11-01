#include <iostream>
#include <filesystem>
#include <fstream>

uint16_t memory_size = 0xFFF;
uint16_t memory[memory_size];

  constexpr uint8_t fontset_size = 80;
  constexpr uint8_t fontset[fontset_size] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
  };
  constexpr size_t FONTSET_START = 0x50;

std::ifstream load_rom() {
  namespace fs = std::filesystem;
  constexpr size_t ROM_Start = 0x200;

 fs::path dir_path = "/home/workspace/projects/emu_chip8/ROM";
 fs::path rom_path = dir_path / "IBM Logo.ch8";
 if (!fs::exists(rom_path)) {
    std::cerr << "I can't locate the file in " << rom_path"\n" << "Check opcodes.cpp rom_path & dir_path";
    return 1;
  }

uint16_t romsize fs::rom_size(rom_path);
if (ROM_Start + romsize > sizeof(memory)) {
    throw std::runtime_error("File too large for array");
  }

// Error check
std::ifstream rom(rom_path, std::ios::binary);
if (!rom.is_open()) {
    std::cerr << "I couldn't open the rom" << std::endl;
    return 1; 
  }

// safety check - assisted by AI
size_t max_allowed_bytes = memory_size - ROM_Start;
size_t bytes_to_read = (romsize > max_allowed_bytes) ? max_allowed_bytes : romsize;
 
rom.read(reinterpret_cast<char*>(&memory[ROM_Start]), bytes_to_read;

