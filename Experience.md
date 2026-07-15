So why did I work on this?
I wanted a project that wasn't just a generic to do list, or a basic boring project. I wanted something cool and practical.
Initially I had planned a Bill of Materials (BOM) but I couldn't achieve what I wanted in a reasonable amount of time. The research component of the project was enormous, spending tens of hours looking up ores, minerals and their extraction methods. Took way too long to get to a product I was happy with. So I swapped to CHIP8.

The purpose of the CHIP8 is to understand how the hardware and software layer interact - of course abstracted.
Understanding the Fetch, Decode, Execute cycle, and how to implement that in code.
I also didn't want to just rely on tutorials, there is a bit too much handholding. Being able to see a problem and solve it through programming is where I would say the value is. Tutorials provide way too much of a crutch, sure they explain it, but hitting walls, getting frustrated, seeing in hindsight how easy a problmen was to solve and thinking 'gah I'm dumb', that's were I feel the true learning is.

I understand C at a reasonable level, and knew at some point C++ was going to need to enter the picture if I was going to operate at the OS layer. I decided this project was the one to do it on.

The resources I used were:
	http://devernay.free.fr/hacks/chip8/C8TECH10.HTM
	https://tobiasvl.github.io/blog/write-a-chip-8-emulator/#display
	
There is certainly little-no handholding in these, with the former being pure documentation, the latter being a general overview.

With any C project, I pull together my own Makefile. I like to understand and see the compilation pipeline this way, get used to flags and doing it myself. After reading Chapter 1 of CS:APP (Computer Systems: A programmers perspective), Makefiles actually start making sense, you're stitching the whole program together to output the exe at the end.

For graphics, I decided on Simple DirectMedia Layer3 (SDL3). I'm not sure how I arrived at SDL3, I think I just googled how to generate a window or something.
The documentation was a bit confusing due to there being relatively little explanations for functions.
However, given SDL was just a means to generate a renderer and window - I was happy to throw questions at Claude and Gemini to show me where my errors were in my attempts (not wasting time on small ROI items).

Completed Window & Renderer:
![[Pasted image 20260619065602.png]]


Fetch
	Where in ROM is instruction
		How does it get to Program Counter?
		`From ROM get opcode `
	Point to Program Counter
	Read Instruction from program Counter
	Compare against Opcodes
	

Opcodes (decode)
	This is the decode cycle
	Still need to make the fetch portion

clear_screen
	for the 64x32 display set each pixel to 0
	`void *memset(void *str, int c, size_t n);`
	