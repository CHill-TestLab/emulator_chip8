#include <SDL2/SDL.h>

// This will need some adjustment and personalisation
// Overall it is quite straightforward
// SDL_Window | SDL_Renderer | SDL_Event = data types
// SDL: SDL_PollEvent, SDL_SetRenderDrawColor etc. are functions
// 
int chip8_display() {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_Window* window = SDL_CreateWindow (
    "CHIP-8", // Get ROM Name and make title
    SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
    640, 320,
    SDL_WINDOW_SHOWN
  );

  bool framebuffer[32][64]; //temporary for testing
  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  bool running = true;
  SDL_Event user_event;
  while (running) {
    while (SDL_PollEvent(&user_event)) {
      if (user_event.type == SDL_QUIT) running = false;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // black
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // white
    for (int y = 0; y < 32; y++) {
      for (int x = 0; x < 64; x++) {
        if (framebuffer[y][x]) {
          SDL_Rect pixel = {x * 10, y * 10, 10, 10};
          SDL_RenderFillRect(renderer, &pixel);
        }
      }
     }
    SDL_RenderPresent(renderer);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  return 0;
}
