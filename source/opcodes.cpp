#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <filesystem>
#include <stack>
#include <cstring>

// prototypes
std::string get_filepath();
std::bool check_file(path);
std::bool load_rom(void);
fetch()
decode()

int main(){
  class CHIP8{
    // CHIP8 Specifications
    uint8_t memory[0x1000];
    uint8_t display[64*32]{};
    char *program_counter;            // points to current instructions
    uint16_t *index_register;         // 
    uint8_t delay_timer;              // 60HZ
    uint8_t sound_timer;              // if !0 beep
    uint8_t variable_register[0x10];
    std::stack<uint16_t> chip8_stack;
  };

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

// ROM Retrieval

// Prompt User for ROM
  get_filepath() {
    std::string path;
    std::cout << "File Path: " << std::endl;
    std::getline(std::cin, path);

    if (!path) {
      std::cerr << "Path: " << path << "Failed \n";
    }
    return path;
  }

  check_file(path) {
    std::vector<std::byte>
    file(path, std::ios::binary);
    if (!file) throw std::runtime_error("File Error");
  }

//  Load ROM to Memory
load_rom() {
  namespace fs = std::filesystem;
  constexpr size_t ROM_Start = 0x200;

  check_file(path);

  auto size = fs::file_size(file); 

  if (ROM_Start + size > sizeof(memory))
    throw std::runtime_error("File too large for array");

  file.read(static_cast<char*>(memory) + ROM_Start, size);

};

// Fetch - get 

fetch() {
  opcode = ROM_Start;
  *program_counter = memory[opcode];
  std::cout << "Opcode: " << *program_counter << std::endl;
}

//Decode Section
decode() {
  //switch (*program_counter) {
  //  case 00E0: // set all pixels to 0
  //    memset(*display, 0, sizeof(display));
  //    std::cout << "Memset =" << memset << std::endl;
  //    break;
  //  case '1NNN': // set PC to NNN
  //    //  *program_counter =
  //    //
  //    break;
  //  case 'set_regVX': // any general register
  //    break; 
  //  case 'add_regV'X : // any general register
  //    break;
  //  case 'set_regindex':
  //    break;
  //  case 'draw':
  //    break;
  //  case 'clear_screen':
  //    break;
  //  case 'clear_screen':
  //    break;
  //  case 'clear_screen':
  //    break;
  //
  //}
}
