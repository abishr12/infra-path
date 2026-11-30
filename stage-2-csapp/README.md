# Stage 2: C & computer systems

Moved after the shell stage (2026-11-30): practical work first, theory when it pays off.

Textbook: *Computer Systems: A Programmer's Perspective*, 3rd ed. (avoid the Global Edition).
Lectures: CMU 15-213, https://www.cs.cmu.edu/~213/ · Labs: https://csapp.cs.cmu.edu/3e/labs.html

Exit criteria: write C, debug it in gdb, read assembly, build a working allocator.

## Progress

- [x] Week 0: x86-64 VM, gcc/gdb/make/valgrind, lab handouts in `~/labs` on the VM
- [x] Data representation, first pass: read CS:APP 2.1–2.4 (2026-11-30)
  - [ ] Review as needed: byte order (2.1.3), two's complement (2.2.3), signed vs. unsigned (2.2.5), overflow (2.3.2), negation (2.3.3)
  - [ ] (optional) Data Lab (36/36 on `btest`)
- [ ] Machine-level code: CS:APP 3.1–3.10 · 5 machine-level lectures
  - [ ] Bomb Lab
  - [ ] (optional) Attack Lab
  - [ ] Can read a function's assembly and explain its stack frame
- [ ] Linking: CS:APP ch. 7
  - [ ] Static and shared library; inspect with nm, objdump, readelf
  - [ ] LD_PRELOAD malloc interposer
- [ ] Virtual memory: CS:APP 9.1–9.9
  - [ ] Can explain what happens on `malloc(32)`
- [ ] Malloc Lab: implicit → explicit → (optional) segregated free lists
  - [ ] Passes all traces; design trade-offs written up

Notes go in [notes/](notes/).
