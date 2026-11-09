#include <iostream>
#include <chrono>
#include <thread>
#include <stack>

uint16_t *program_counter;
uint16_t *stack_pointer;
uint16_t *index_register;
uint8_t variable_register[0xF];

uint8_t delay_timer = 0;
uint8_t sound_timer = 0;

timers(){
  // if timer > 0; subtract 1 x 60 / 1 second
  if (sound_timer > 0){
    cout << '\a';
    sound_timer - 1 % 60 / std::chrono::seconds one_second(1);
  }
  if (delay_timer > 0) {
    delay_timer - 1 % 60 / std::chrono::seconds one_second(1);
  }
}
