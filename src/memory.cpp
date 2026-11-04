#include <iostream>
#include <filesystem>
#include <fstream>
#include <cstdint>
#include <stdexcept>
#include <algorithm>
#include <iterator>

constexpr size_t memory_size = 0x1000;
uint16_t memory[memory_size];

namespace fs = std::filesystem;

//fs::path dir_path = "~/workspace/projects/emu_chip8/ROM";
//fs::path rom_path = dir_path / "IBMLogo.ch8";

constexpr uint8_t fontset[] = {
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

bool load_rom(const fs::path& rom_path) {
  std::copy(std::begin(fontset), std::end(fontset), memory + FONTSET_START);
  static_assert(FONTSET_START + sizeof(fontset) <= sizeof(memory));

  constexpr size_t ROM_Start = 0x200;
  if (!fs::exists(rom_path)) {
      throw std::runtime_error("I couldn't find: " + rom_path.string());
    }

  uintmax_t romsize = fs::file_size(rom_path);
  if (ROM_Start + romsize > sizeof(memory)) {
      throw std::runtime_error("File too large for array");
    }

  std::ifstream rom(rom_path, std::ios::binary);
  if (!rom.is_open()) {
      throw std::runtime_error("I couldn't open the file"); 
    }

  size_t max_allowed_bytes = memory_size - ROM_Start;
  size_t bytes_to_read = (romsize > max_allowed_bytes) ? max_allowed_bytes : romsize;

  rom.read(reinterpret_cast<char*>(&memory[ROM_Start]), bytes_to_read);
  return true;
}

int main(int argc, char** argv) {
  if (argc < 2) {
      std::cerr << "usage: " << argv[0] << " <rom>\n";
   }
  load_rom(argv[1]);

  std::cerr << "Font 0x50: " << memory[0x50] << "\n";
  std::cerr << "ROM 0x200: " << memory[0x200] << "\n";
}

