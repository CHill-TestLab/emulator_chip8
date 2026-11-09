#include <iostream>
#include <chrono>
#include <stack>

uint16_t *program_counter;
uint16_t *stack_pointer;
uint16_t *index_register;
uint8_t variable_register[0xF];
std::stack<uint16> stack;

uint8_t delay_timer = 0;
uint8_t sound_timer = 0;

int main(void){
  // if timer > 0; subtract 1 x 60 / 1 second
  if (sound_timer > 0){
    std::cout << '\a';
    std::chrono::seconds(1);
    sound_timer = 10 - (1 * 60); 
  }
  if (delay_timer > 0) {
    delay_timer = 10- (1 * 60);
    std::chrono::seconds(1);
  }
}
