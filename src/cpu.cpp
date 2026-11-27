#include <iostream>
#include <chrono>
#include <stack>
#include <thread>

uint16_t *program_counter;
uint16_t *stack_pointer;
uint16_t *index_register;
uint8_t variable_register[0xF];
std::stack<uint16_t> stack;

uint8_t delay_timer = 10;
uint8_t sound_timer = 20;

int main(void){

  constexpr auto delay = std::chrono::microseconds{16667};

  std::this_thread::sleep_for(delay);
  while (sound_timer || delay_timer > 0){
    if (sound_timer > 0) {
      sound_timer--;
      std:: cout << '\a' << std::flush;
    };
   
    if (delay_timer > 0) {
      delay_timer--;
    };
    std::cout << "DT: " << +delay_timer << '\n';
    std::cout << "ST: " << +sound_timer << '\n';
  };
}
