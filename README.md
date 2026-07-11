
```mermaid
flowchart TD
    A[Start] --> B{Is input valid?}
    B -->|Yes| C[Process data]
    B -->|No| D[Throw error]
    C --> E[Save to database]
    D --> F[Return error message]
    E --> G[Return success]
```


35 two byte opcodes             | unsigned short opcode;opcode

4K memory                       | unsigned char memory[4096];

15 8-bit general registers      | unsigned char V[16];

Index register                  | unsigned short I;

Program Counter                 | unsigned short pc;

Memory Map:
    Chip 8 interpreter          | 0x000 - 0x1FF
    Built in 4x5 pixel font set | 0x050 - 0x0A0
    Program ROM and work RAM    | 0x200 - 0xFFF

Black and White 2048 (64 x 32)  | unsigned char gfx[64 * 32];

Two 8-bit Timer registers:

                                | unsigned char delay_timer;
                                | unsigned char sound_timer;

Stack is used to remember the current location before a jump:
                                | unsigned short stack[16];
Stack Pointer                   | unsigned short sp;

Hex Based Key Pad               | unsigned char key[16];

# emulator_chip8
