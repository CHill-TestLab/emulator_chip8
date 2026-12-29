# CHIP-8 Emulator TODO

I fed the whole project into Claude to tell me everything I need to work on

Nov 29, 2026 · 

This won't compile or link yet. The architecture is the real problem, then the opcode logic, then the missing features. Fixes below are pointers, not solutions.

## 1. Architecture (blockers)

- [ ] **One `main`.** cpu.cpp, memory.cpp and main.cpp each define one. The others become functions or methods.
- [ ] **One `CHIP8` class at namespace scope**, in a header, owning memory, display, PC, I, V, stack, timers and keypad. Right now the class is defined *inside* `main`, never instantiated, and all-private. The same state is also redeclared as globals in cpu.cpp, and `memory` lives in memory.cpp. That's why opcodes.cpp can't see anything. Fetch, decode, the opcode handlers and `load_rom` should be methods.
- [ ] **Headers.** Use `#include "display.h"` with quotes; angle brackets are for system headers. Write chip8.h and display.h with declarations.
- [ ] **Prototype mismatches.** main.cpp declares `bool load_rom(void)`, calls `load_rom(file_path)`, and memory.cpp defines `load_rom(const fs::path&)`. `fetch()` and `decode()` are declared with no args but called with args. `check_file` is declared and never defined.
- [ ] **Build setup.** Use a Makefile or CMake linking SDL2, with `-Wall -Wextra -Wpedantic -g -fsanitize=address,undefined`. Run clang-format too, since the indentation currently hides your brace errors.

## 2. Types and sizes (silent bugs)

- [ ] **PC and I are plain `uint16_t` values, not pointers.** `char *program_counter` in main.cpp is the wrong type as well. Every `*program_counter` in your code dereferences an uninitialised pointer. `stack_pointer` in cpu.cpp is redundant.
- [ ] **`variable_register[0xF]` has 15 entries.** V0 to VF is 16, so VF writes overflow. This is in cpu.cpp and main.cpp.
- [ ] **`memory[0xFFF]` in main.cpp is 4095 bytes.** You need 0x1000.
- [ ] **memory.cpp: `uint16_t memory[]` must be `uint8_t`.** As written:
  - `sizeof(memory)` is 8192, so your bounds checks are wrong.
  - `&memory[ROM_Start]` puts the ROM at byte offset 0x400.
  - The font gets widened.
- [ ] **Initialise state:** PC = 0x200, display and registers zeroed, timers 0. The 10/20 in cpu.cpp are test values.
- [ ] **Stack:** `.top()` and `.pop()` on an empty `std::stack` is UB. Guard it, and consider capping at 16.

## 3. Syntax errors

**main.cpp**

- [ ] Missing `;` after the class definition.
- [ ] `TRUE` should be `true`.
- [ ] `get_filepath(); {` is a call followed by a bare block. A definition needs a return type and no `;` after the parameter list. The closing `}` is also missing.
- [ ] On a bad path you print an error and return the path anyway. Exit or re-prompt.
- [ ] `std::getline` won't expand `~`, and neither will `std::filesystem`.

**opcodes.cpp**

- [ ] `fetch(); {` has the same function-header problem, plus no return type.
- [ ] Hex case labels `E`, `A`, `B`, `C`, `D`, `F` need `0x`.
- [ ] `switch(...)` with no braces in cases 0 and E, and `switch(nib4):` with a colon in F.
- [ ] `case 7 //` is missing its colon (8xy7).
- [ ] `} else }` in 8xy6 and 8xyE. A stray `}` also closes `switch(nib4)` early, so the outer `case 7` becomes a duplicate.
- [ ] A missing `;` after `uint8_t LSB = ...`.
- [ ] Unneeded `#include <SDL2/SDL.h>`.

## 4. Fetch / decode

- [ ] **Fetch** reads two bytes at PC, combines them big-endian, then does PC += 2 immediately. Currently `opcode = ROM_Start` uses an undeclared variable, a constant that's local to another file, and then writes memory *contents* into the PC.
- [ ] Print opcodes in hex.
- [ ] Either split fetch, decode and execute to match your prototypes, or delete the prototypes.
- [ ] Add a `default:` that logs the unknown opcode and halts.
- [ ] **Group 0:** switch on the full opcode (00E0 and 00EE), not nib4. Right now case 0 has no `break` and falls into 1NNN.

## 5. Opcode bugs

**Systemic**

- [ ] **Missing `break`** (fall-through) in: 0, 3, 4, 5, 8xy4, D, E. In 9XY0 the `break` sits inside the `if`, so a false condition falls through.
- [ ] **Case bodies that declare variables need `{}`** (`sum` in 8xy4, `LSB` in 8xy6).
- [ ] **Register index vs register value.** `nib2` and `nib3` are register *numbers*. 8xy1 to 8xy7 use them as values. Index `variable_register[]` instead.
- [ ] **`switch(cond;)` in 3XNN, 4XNN and 5XY0** isn't valid. It should be an `if`.
- [ ] **`=+ 2` assigns +2.** It's wrong in 3, 4, 5 and 9. You want an increment.

**Per opcode**

- [ ] **2NNN:** PC is already advanced, so push it as-is, not `+1`.
- [ ] **6XNN:** sets Vx from Vy. It should use NN.
- [ ] **7XNN:** adds `addr` (NNN). It should use `opval` (NN).
- [ ] **8xy4:**
  - `case sum > 255:` isn't valid, since case labels must be constants.
  - `=<` isn't an operator.
  - The result is sum mod 256, not `sum - 255`.
- [ ] **8xy5 / 8xy7:**
  - Compare register values, not indices.
  - Compute the result, write Vx, then set VF last, because X can be F.
  - Check whether your reference expects `>=`.
  - 8xy7 also stores into the wrong register using `nib4`, and its comment says "Vx = Vy".
- [ ] **8xy6 / 8xyE:**
  - Wrong register (`nib4`).
  - `MSB` is undeclared.
  - The shift result is discarded.
  - Pick a shift quirk (VIP copies Vy first, CHIP-48+ shifts Vx in place) and be consistent.
- [ ] **CXNN:** the distribution is 1 to 255. It should start at 0. Also delete the stale "NEED TO ADD AND" comment.
- [ ] **ANNN / Fx1E:** fine once I is a value.
- [ ] **Ex9E / ExA1:** switch on `opval`. Both are empty.
- [ ] **Fx group:** switch on `opval` (the low byte), not nib4. Fx15, Fx55 and Fx65 all have nib4 == 5, so you can't distinguish them.
- [ ] **Fx0A:** `switch()` is empty.
- [ ] **Unimplemented:** DXYN, Fx29, Fx33, Fx55, Fx65.

## 6. Missing features

- [ ] **DXYN.**
  - Start coordinates come from Vx and Vy values, wrapped to 64x32.
  - Read N bytes at I. Each byte is a row of 8 pixels.
  - XOR the bits into the display.
  - VF = 1 if any lit pixel was turned off, otherwise 0.
  - Clip at the edges, and set a draw flag.
- [ ] **Keypad:** a 16-entry state array, with SDL scancodes mapped to the 1234/QWER/ASDF/ZXCV layout.
- [ ] **Fx0A:** don't block the program. Rewind the PC until a key is pressed so timers and rendering keep running.
- [ ] **Fx29:** glyphs are 5 bytes each. You need `FONTSET_START` and the fontset visible outside memory.cpp.
- [ ] **Fx33:** BCD digits go to I, I+1 and I+2.
- [ ] **Fx55 / Fx65:** the range is inclusive of Vx. Decide on the I-increment quirk.
- [ ] **Main loop timing:**
  - Run about 10 cycles per 60 Hz frame, tick both timers once per frame, then render and poll events.
  - cpu.cpp's prototype sleeps once *outside* the loop, so timers burn down instantly. The sleep belongs inside the loop, once per frame.
  - `\a` for sound is a placeholder. Use SDL audio later.
- [ ] **Bounds checks** on PC, I+n and ROM loads, at least as asserts.

## 7. display.cpp

- [ ] `framebuffer` is a local, uninitialised `bool[32][64]`, so reading it is UB. It must be the emulator's display. Pick one representation: main.cpp uses a flat `uint8_t[64*32]`, display.cpp uses `bool[32][64]`.
- [ ] `chip8_display()` owns the loop and blocks everything. Split it into `init`, `render(display)`, `poll_input` and `shutdown`.
- [ ] Null-check `SDL_Init`, `SDL_CreateWindow` and `SDL_CreateRenderer`.
- [ ] `SDL_Quit` is missing.
- [ ] Replace the magic numbers 10, 64 and 32 with constants.
- [ ] Render only when the draw flag is set.

## 8. memory.cpp / cpu.cpp cleanup

- [ ] `argc < 2` prints usage but doesn't return, so `argv[1]` is dereferenced as null.
- [ ] Wrap `load_rom` in try/catch in the real main.
- [ ] The size check throws, so the `bytes_to_read` clamp is dead code. Keep one.
- [ ] Check the stream state or `gcount()` after reading.
- [ ] Printing a `uint8_t` prints a char. Use unary `+` (you already do this in cpu.cpp).
- [ ] cpu.cpp: add `<cstdint>`, and drop the stray `;` after `if` blocks.

## Order of attack

1. Get it compiling with the class structure and only 00E0, 1NNN, 6XNN, 7XNN, ANNN and DXYN. Run IBM Logo.
2. Add 2NNN, 00EE, 3 to 5, 9, BNNN, CXNN, then the 8xy\* group, then Fx.
3. Run the Timendus chip8-test-suite and fix whatever it flags. It will expose the quirk decisions.
4. Keypad, real timer loop, sound.
