#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <filesystem>
#include <stack>
#include <cstring>

// prototypes
std::string get_filepath();
bool check_file(std::filesystem::path);
bool load_rom(void);
bool fetch(); //temporary prototype - adjust datatype
bool decode(); //temporary prototype - adjust datatype

int main(){
  class CHIP8{
    // CHIP8 Specifications
    uint8_t memory[0x1000];
    uint8_t display[64*32]{};
    char *program_counter;            // points to current instructions
    uint16_t *index_register;         // 
    uint8_t delay_timer;              // 60HZ
    uint8_t sound_timer;              // if !0 beep
    uint8_t variable_register[0xF];
    std::stack<uint16_t> chip8_stack;
    }

  // flow of program
  std::string file_path = get_filepath();
  load_rom(file_path);
  // main loop
  while(TRUE) {
    fetch(*program_counter);
    decode(*program_counter);

   }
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
  get_filepath(); {
    std::string path;
    std::cout << "File Path: " << std::endl;
    std::getline(std::cin, path);

    if (!std::filesystem::exists(path)) {
      std::cerr << "Path: " << path << "Failed \n";
    }
    return path;
  }

//  Load ROM to Memory
load_rom(); {
  namespace fs = std::filesystem;
  constexpr size_t ROM_Start = 0x200;

  check_file(); {
    std::vector<std::byte>
    file(file_path, std::ios::binary);
    if (!file_path) throw std::runtime_error("File Error");
  }
  auto size = fs::file_size(file); 

  if (ROM_Start + size > sizeof(memory))
    throw std::runtime_error("File too large for array"); // Maybe just increase the size?

  file.read(static_cast<char*>(memory) + ROM_Start, size);
};

// while()
fetch(); {
  opcode = ROM_Start;
  *program_counter = memory[opcode];
  std::cout << "Opcode: " << *program_counter << std::endl;

  // Segment opcodes
  uint8_t nib1 = (opcode & 0xF000) >> 12;
  uint8_t nib2 = (opcode & 0x0F00) >> 8; // X
  uint8_t nib3 = (opcode & 0x00F0) >> 4; // Y
  uint8_t nib4 = (opcode & 0x000F);      // N
  uint8_t opval= (opcode & 0x00FF);      // NN
  uint16_t addr= (opcode & 0x0FFF);      // NNN

  switch(nib1) {
    case 0:
      switch(nib4) {
        case 0:
          clear_screen();
        case E: //return from subroutine
          *program_counter = chip8_stack.top();
          chip8_stack.pop();
          
      }
    case 1: //jump
      *program_counter = addr;

    case 2: //call subroutine
      chip8_stack.push(*program_counter + 1);
      *program_counter = addr;

    case 3: // if Vx == kk skip next instruction
      switch(variable_register[nib2] == opval;) {
          *program_counter + 2;
      }

    case 4: // if Vx != kk skip next instruction
      switch(variable_register[nib2] != opval;) {
        *program_counter + 2;
      }

    case 5: // if Vx == Vy skip next instruction 
      switch(variable_register[nib2] == variable_register[nib3];) {
        *program_counter + 2;
      }
      
    case 6: // Set Vx = kk
      variable_register[nib2] = variable_register[nib3];

    case 7: // Set Vx = Vx + kk
      variable_register[nib2] = variable_register[nib2] + addr;

    case 8:
      switch(nib4) {
        case 0:
          variable_register[nib2] = variable_register[nib3];

        case 1: // Vx = Vx OR Vy
          variable_register[nib2] = nib2 | nib3; 

        case 2: // Vx = Vx AND Vy:
          variable_register[nib2] = nib2 & nib3;

        case 3: // Vx = Vx XOR Vy
          variable_register[nib2] = nib2 ^ nib3;

        case 4: // Vx = Vx ADD Vy | only lowest 8 bits (255) are stored
          int sum = nib2 + nib3;
          switch(sum){
            case sum > 255:
              variable_register[nib2] = sum - 255;
              variable_register[0xf] = 1;

            case sum =< 255:
              variable_register[nib2] = sum;
              variable_register[0xf] = 0;
            }
        
        case 5: // Vx = Vx SUB Vy 
          if (nib2 > nib3) { 
            variable_register[0xf] = 1;
          } else {
              variable_register[0xf] = 0;
          } 
          variable_register[nib2] = variable_register[nib2] - variable_register[nib3];

        case 6: // Vx = Vx SHR 1
         uint8_t LSB = (nib2 & 0b0001)
            if (LSB == 1){
              variable_register[nib4] = 1;
          } else } 
              variable_register[nib4] = 0;
          }
        case 7:

        case 8::
        case 9:
        case 10:
        case 11:
    
      }
}



//Decode Section
// decode(); {
//  opcode
//  switch (*program_counter) {
//    case 00E0: // set all display pixels to 0
//      memset(*display, 0, sizeof(display));
//      std::cout << "Memset =" << memset << std::endl;
//      break;
//
//    case '1NNN': // set PC to NNN
//      //  *program_counter =
//      //
//      break;
//    case 'set_regVX': // any general register
//      break; 
//    case 'add_regV'X : // any general register
//      break;
//    case 'set_regindex':
//      break;
//    case 'draw':
//      break;
//  }
//}
}
