# Project:  Chip-8 Emulator
 - To learn systems programming basics
 - Fetch, Decode, Execute cycle

# Language: C++
 Wanted to try C++ 
 Abstracted expandable arrays
 Required *pointers

# Reference Guides

## tobiasvl's "Guide to making a CHIP-8 emulator"
Provided a good overview of a CHIP-8
Provided font to use
SDL Library to use for screen rendering

# Lessons

## Bitwise Operations
- Manipulating bits by using low level bitwise operators

### Bit Shifting
- To isolate each nibble (1/2 Byte) left-most bits must be shifted to the right-most position:
  `  uint8_t nib1 = (opcode & 0xF000) >> 12;
    uint8_t nib2 = (opcode & 0x0F00) >> 8; // X
    uint8_t nib3 = (opcode & 0x00F0) >> 4; // Y
    uint8_t nib4 = (opcode & 0x000F);      // N
    uint8_t opval= (opcode & 0x00FF);      // NN
    uint16_t addr= (opcode & 0x0FFF);      // NNN
`
## Nibbles
- Bit     = 0 or 1
- Nibble  = 4 bits or a half byte
- Byte    = 8 bits
- Opcode  = 2 bytes or 16 bits

Why Nibbles?

## Hexadecimal Notation
- 0 - F or 0 - 15 || Base 16 numbering system
- Mathematically (2, 4, 8, 16) it makes sense to think about bytes and opcodes in hexadecimal
- It is tricky at first, but it makes comprehension of bit shifting much simpler

## SDL Library


