WIP (On BackBench - only a couple of opcodes to go  + tonnes of troubleshooting; 
wanted to prioritise crud ticket queue project)

Most of the interesting code is in the opcodes.cpp 95% done by me

# Project:  Chip-8 Emulator
 - To learn systems programming basics
 - Fetch, Decode, Execute cycle
 - Similar to virtualisation; extension of prior study

### Language: C++

### Reference Guides

#### tobiasvl's "Guide to making a CHIP-8 emulator"

#### Cowgod's Chip-8 Technical Reference

### Lessons Learned

#### Bitwise Operations

##### Bit Shifting

#### Hexadecimal Notation

#### SDL Library
- Read it was used widely and stable
- Had Claude contribute the bones of SDL to get a functioning display

#### Randomiser
- For Opcode: Cxkk, a random number is to be generated and added to the value kk
- I used the C++ <random> library 
- rand from the stdlib would have sufficed, but I wanted something with real use cases

### Debugger
- After reading all ROMs don't automatically work
- I realised the need for a debugger

- I chose a basic cmdline debugger initially with plans for a GUI if necessary




