#define SDL_MAIN_HANDLED
#include <iostream>
#include <stack>
#include <SDL3/SDL.h>


uint8_t memory[4096];
uint8_t display[64*32];
// pointer to current instructions in memory
uint16_t *program_counter = 0x200;
//
// stack only holds return addresses, saved Program Counter values
std::stack<uint16_t> chip8_stack;   // pointer to top of the stack


int main (int argc, char* argv[]) {
 
  // start up SDL
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL Initialisation failed: %s\n", SDL_GetError());
    return 1;
  }
 
  // create a window in SDL
  SDL_Window *window = SDL_CreateWindow("CHIP-8 Emulator", 640,480, 0);
  if (window == nullptr) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }
  // render a blank screen, close window and quit if fails
  SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
  if (renderer == nullptr) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create renderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }
 
  bool is_running = true;
  SDL_Event event;

  while (is_running) { 
   while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        is_running = false;
      }
    }
    SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
  }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;

  // TODO: Load ROM into CHIP8 memory
  // memcpy(*memory, ROM, sizeof(ROM))
}


