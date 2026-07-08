#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <filesystem>
#include <stack>
#include <cstring>

uint8_t memory[4096];
uint8_t display[64*32];
char *program_counter;
std::stack<uint16_t> chip8_stack;

// Load Font to Memory
constexpr uint8_t fontset[80] = {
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

// Prompt User for ROM
void prompt_user(){
  std::string path;
  std::cout << "File Path: " << std::endl;
  std::getline(std::cin, path);
}
if (!file) {
  std::cerr << "Path: " << path << "Failed \n";
  prompt_user();
}

//  Load ROM to Memory

namespace fs = std::filesystem;
constexpr size_t ROM_Start = 0x200;

std::ifstream file(path, std::ios::binary);
if (!file) throw std::runtime_error("File Error");

auto size = fs::file_size(path); 

if (ROM_Start + size > sizeof(memory))
  throw std::runtime_error("File too large for array");

file.read(reinterpret_cast<char*>(memory) + ROM_Start, size);


// Fetch

bool fetch() {
  *program_counter = memory[ROM_Start];
  std::cout << "Opcode: " << *program_counter << std::endl;
  return *program_counter;
}





//Decode Section

switch (*program_counter) {
  case 00E0: // set all pixels to 0
    memset(*display, 0, sizeof(display));
    std::cout << "Memset =" << memset << std::endl;
    break;
  case '1NNN': // set PC to NNN
    //  *program_counter =
    //
    break;
  case 'set_regVX': // any general register
    break; 
  case 'add_regV'X : // any general register
    break;
  case 'set_regindex':
    break;
  case 'draw':
    break;
  case 'clear_screen':
    break;
  case 'clear_screen':
    break;
  case 'clear_screen':
    break;

}
