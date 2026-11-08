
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


