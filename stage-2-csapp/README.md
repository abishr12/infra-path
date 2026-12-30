# Stage 2: C & computer systems

Moved after the shell stage (2026-11-30): practical work first, theory when it pays off.

For now, use the [local Global Edition](../study-notes.md#local-books-by-stage) of *Computer Systems: A Programmer's Perspective*, 3rd ed.

Lectures: CMU 15-213, https://www.cs.cmu.edu/~213/ · Labs: https://csapp.cs.cmu.edu/3e/labs.html

Exit criteria: debug C in gdb, read assembly, build a working allocator. Lean plan (2026-12-01): Data Lab, Attack Lab and in-depth linking/virtual memory moved to the roadmap's Deep dives.

## Progress

- [x] Week 0: x86-64 VM, gcc/gdb/make/valgrind, lab handouts in `~/labs` on the VM
- [x] Data representation, first pass: read CS:APP 2.1–2.4 (2026-11-30)
  - [ ] Review as needed: byte order (2.1.3), two's complement (2.2.3), signed vs. unsigned (2.2.5), overflow (2.3.2), negation (2.3.3)
- [ ] Machine-level code: CS:APP ch. 3 as needed
  - [ ] Bomb Lab
  - [ ] Can read a function's assembly and explain its stack frame
- [ ] Linking, light (1–2 days)
  - [ ] Shared library; inspect with nm, objdump
  - [ ] LD_PRELOAD malloc logger
- [ ] Malloc Lab: implicit → explicit free lists (virtual memory: CS:APP 9.9 as needed)
  - [ ] Can explain what happens on `malloc(32)`
  - [ ] Passes all traces; design trade-offs written up

## Go alongside the C labs

- [ ] Build a small Go CLI, such as a JSON log parser.
- [ ] Test valid and malformed input with `go test ./...`.
- [ ] Run the tests on every push with GitHub Actions. Check that a failing test blocks a green build, then fix it.

Notes go in [notes/](notes/).
