# Stage 1: Linux systems programming: build a shell

Approach: the work comes first. Build each milestone, run it, break it. Reach for theory only when you're stuck or something surprises you; each milestone lists where to look.

References: *The Linux Programming Interface* (TLPI) · CS:APP ch. 8 · Shell Lab: https://csapp.cs.cmu.edu/3e/labs.html

Done when your shell passes all 16 Shell Lab traces and runs `ls -l | grep foo > out.txt`, `sleep 100 &`, `jobs` and `fg`, and Ctrl-C/Ctrl-Z behave like bash.

## Milestones

- [x] **M0: processes warm-up.** Small programs that `fork`, `exec` and `wait`; predict their output before running. Done 2026-12-01: `m0/` (fork1, fork2, exec1, mini shell with `cd` and `exit` built-ins).
  If stuck: CS:APP 8.4 · TLPI ch. 24–27
- [x] **M0.5: bridge: not waiting, and signals.** Done 2026-12-02: `m0/mini.c` (`&` + SIGCHLD reaper), `m0/catch.c` (SIGINT handler). M0 only covered "start a child and wait for it". Shell Lab also assumes background jobs, zombies and signals, so meet each problem here first in small programs:
  1. Add `&` to `mini.c` (skip `waitpid`), then find the zombie (`<defunct>`) in `ps`.
  2. Signals from outside: run `sleep 100` in bash and send it `kill -STOP`, `-CONT`, `-INT` from a second terminal; watch its state (`S`, `T`, gone) in `ps`.
  3. A tiny program with a `SIGINT` handler that prints "caught Ctrl-C" instead of dying.
  4. A `SIGCHLD` handler in `mini.c` that reaps background children, so the zombies from step 1 go away.

  After this, `mini.c` is a small `tsh.c`, and M1 is "do it properly, with a job list".
  If stuck: CS:APP 8.4–8.5 · TLPI ch. 20, 26
- [x] **M1: Shell Lab core.** `eval`, built-ins (`quit`, `jobs`, `bg`, `fg`), foreground/background jobs. Done 2026-12-15 in `m1/tsh.c`.
  If stuck: CS:APP 8.4–8.5 · TLPI ch. 34 (process groups, job control)
- [x] **M2: Shell Lab signals.** `SIGCHLD`, `SIGINT`, `SIGTSTP` handlers; no races; all 16 traces match `tshref`. Job behavior verified 2026-12-23. Error wording differs in traces 14 and 15.
  If stuck: CS:APP 8.5 · TLPI ch. 20–22
- [x] **M3: redirection.** `<`, `>`, `>>` with `open` + `dup2`. Verified all three individually in `m3/tsh.c` on 2026-12-24. The parser handles one redirection per command.
  If stuck: TLPI ch. 4–5
- [ ] **M4: pipes.** `cmd1 | cmd2 | ...` with `pipe` + `dup2`; whole pipeline in one process group.
  If stuck: TLPI ch. 44
- [ ] **M5: show it off.** A short demo script or recording of your shell doing real work; jot down the bugs that bit you in `notes/`.

Code lives on the VM in `~/labs/shlab-handout/`; copy `tsh.c` back here when you finish each milestone.

## Optional practice after the demo

Before exercise 44-1, [assess readiness](../roadmap.md#optional-practice-from-the-local-books) using prior work on these skills. Ask about anything still unclear.

- Trace which pipe ends each process has after `fork`, `dup2` and `close` in [pipes.c](m0/pipes.c).
- Predict when `read` returns bytes, blocks, reports EOF or fails. Explain how the order of reads, writes, closes and `waitpid` can leave processes waiting on each other.
- In a small standalone example, uppercase only the bytes actually read with `toupper`. Handle a short read or write and explain how to tell when a full reply has arrived.

**Kerrisk, TLPI exercise 44-1 · Two-way pipes.** In a standalone program, have the parent send input to a child through one pipe. Have the child return uppercase text through a second pipe. Try two lines, then send EOF with Ctrl-D on an empty line. Check that both replies arrive and both processes exit.

Before running it, predict what happens if the parent keeps a copy of the reply pipe’s write end open. Compare that with the second `read` that hung in `m0/pipes.c`.
