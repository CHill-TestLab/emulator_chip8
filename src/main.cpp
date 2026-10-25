#include <iostream>   
#include <string>     
#include <fstream>    
#include <vector>     
#include <filesystem> 
#include <stack>      
#include <cstring>    


// prototypes
int chip8_display();
std::string get_filepath();
bool check_file(std::filesystem::path);
bool load_rom(void);
bool fetch(); //temporary prototype - adjust datatype
bool decode(); //temporary prototype - adjust datatype


int main(){
  class CHIP8{
    // CHIP8 Specifications
    uint8_t memory[0xFFF];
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

// Prompt User for ROM
  get_filepath(); {
    std::string path;
    std::cout << "File Path: " << std::endl;
    std::getline(std::cin, path);

    if (!std::filesystem::exists(path)) {
      std::cerr << "Path: " << path << "Failed \n";
    }
    return path;

