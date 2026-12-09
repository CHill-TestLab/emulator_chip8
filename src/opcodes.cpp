#include <iostream>
#include <string>
#include <stack>
#include <cstring>
#include <random>
#include <SDL2/SDL.h>

#include <display.h>

//random number generator
std::mt19937 gen{std::random_device{}()};
std::uniform_int_distribution<int> d(1, 255);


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
      switch(nib4)
        case 0:
          clear_screen();
          break;
        
        case E: //return from subroutine
          *program_counter = chip8_stack.top();
          chip8_stack.pop();
          break;
          
      }
    case 1: // 1NNN | jump 
      *program_counter = addr;
      break;

    case 2: // 2nnn | call subroutine 
      chip8_stack.push(*program_counter + 1);
      *program_counter = addr;
      break;

    case 3: // 3xkk | if Vx == kk skip next instruction 
      switch(variable_register[nib2] == opval;) {
          *program_counter =+ 2;
          break;
      }

    case 4: // 4xkk | if Vx != kk skip next instruction
      switch(variable_register[nib2] != opval;) {
        *program_counter =+ 2;
        break;
      }

    case 5: // 5XY0 | if Vx == Vy skip next instruction 
      switch(variable_register[nib2] == variable_register[nib3];) {
        *program_counter =+ 2;
        break;
      }
      
    case 6: // Set Vx = kk
      variable_register[nib2] = variable_register[nib3];
      break;

    case 7: // Set Vx = Vx + kk
      variable_register[nib2] = variable_register[nib2] + addr;
      break;

    case 8:
      switch(nib4) {
        case 0: // 8xy0 | set Vx = Vy
          variable_register[nib2] = variable_register[nib3];
          break;

        case 1: // 8xy1 | set Vx = Vx OR Vy
          variable_register[nib2] = nib2 | nib3;
          break;

        case 2: // 8xy2 | Vx = Vx AND Vy
          variable_register[nib2] = nib2 & nib3;
          break;

        case 3: // 8xy3 |  Vx = Vx XOR Vy
          variable_register[nib2] = nib2 ^ nib3;
          break;

        case 4: // 8xy4 | Vx = Vx ADD Vy | only lowest 8 bits (255) are stored
          int sum = nib2 + nib3;
          switch(sum){
            case sum > 255:
              variable_register[nib2] = sum - 255;
              variable_register[0xf] = 1;
              break;

            case sum =< 255:
              variable_register[nib2] = sum;
              variable_register[0xf] = 0;
              break;
            }
        
        case 5: // 8xy5 |  Vx = Vx SUB Vy :
          if (nib2 > nib3) { 
            variable_register[0xf] = 1;
          } else {
              variable_register[0xf] = 0;
          } 
          variable_register[nib2] = variable_register[nib2] - variable_register[nib3];
          break;

        case 6: // 8xy6 | Vx = Vx SHR 1
         uint8_t LSB = (nib2 & 0b0001)
            if (LSB == 1){
              variable_register[0xf] = 1;
          } else } 
             variable_register[0xf] = 0;
            
            variable_register[nib4] >> 1;
            break;
          }
        case 7 // 8xy7 | Vx = Vy
          if (variable_register[nib3] > variable_register[nib2]) {
           variable_register[0xf] = 1;
          } else { 
              variable_register[0xf] = 0;
          }
          variable_register[nib3] = variable_register[nib4] - variable_register[nib3];
          break;

        case E: // 8xyE | Vx = Vx SHL 1
          if (MSB == 1){
            variable_register[0xf] = 1;
        } else }
            variable_register[0xf] = 0;

          variable_register[nib2] << 1;
          break;

    case 9: // 9xy0 | Skip next instruction if Vx != Vy
      if (variable_register[nib2] != variable_register[nib3]) {
        *program_counter =+ 2;
        break;
}
    case A: // Annn | I = nnn
      *index_register = addr;
      break;

    case B: // Bnnn | program_counter = nnn + V0
      *program_counter = addr + variable_register[0x0];
      break;

    case C: // Cxkk | Vx = random byte & kk  
      variable_register[nib2] = d(gen) & opval; // NEED TO ADD BINARY 'AND'
      break;

    case D: // DRW Vx, Vy, nibble
      // read n bytes from memory starting at address stored in I
  //
      //
    case E:
    // Check keyboard
      switch(nib3)
        case 9: // Ex9E | PC increased by 2 if value Vx is in down position
         
        
        case A: // ExA1 | PC increase by 2 if value Vx is in up position
          

    case F:

      switch(nib4):
        case 7: // Fx07 | Vx = delay_timer value
          variable_register[nib2] = delay_timer;
          break;

        case A: // Fx0A | Wait for keypress store key value in Vx
          switch()
  //
        case 5: // Fx15 | delay_timer = Vx
          delay_timer = variable_register[nib2];
          break;

        case 8: // Fx18 | sound_timer = Vx
          sound_timer = variable_register[nib2];
          break;

        case E: // Fx1E | index_register = index_register + Vx
          index_register = index_register + variable_register[nib2];
          break;

        case 9: // Fx29 | index_register = sprite location for digit Vx
  // involves the drawing opcode
  //      index_register =
  //
        case 3: // Fx33 |  

      }
    
}
