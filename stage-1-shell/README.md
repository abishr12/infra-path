# Stage 1: Linux systems programming: build a shell

Approach: the work comes first. Build each milestone, run it, break it. Reach for theory only when you're stuck or something surprises you; each milestone lists where to look.

References: *The Linux Programming Interface* (TLPI) · CS:APP ch. 8 · Shell Lab: https://csapp.cs.cmu.edu/3e/labs.html

Done when your shell passes all 16 Shell Lab traces and runs `ls -l | grep foo > out.txt`, `sleep 100 &`, `jobs` and `fg`, and Ctrl-C/Ctrl-Z behave like bash.

## Milestones

- [x] **M0: processes warm-up.** Small programs that `fork`, `exec` and `wait`; predict their output before running. Done 2026-12-01: `m0/` (fork1, fork2, exec1, mini shell with `cd` and `exit` built-ins).
  If stuck: CS:APP 8.4 · TLPI ch. 24–27
- [ ] **M1: Shell Lab core.** `eval`, built-ins (`quit`, `jobs`, `bg`, `fg`), foreground/background jobs.
  If stuck: CS:APP 8.4–8.5 · TLPI ch. 34 (process groups, job control)
- [ ] **M2: Shell Lab signals.** `SIGCHLD`, `SIGINT`, `SIGTSTP` handlers; no races; all 16 traces match `tshref`.
  If stuck: CS:APP 8.5 · TLPI ch. 20–22
- [ ] **M3: redirection.** `<`, `>`, `>>` with `open` + `dup2`.
  If stuck: TLPI ch. 4–5
- [ ] **M4: pipes.** `cmd1 | cmd2 | ...` with `pipe` + `dup2`; whole pipeline in one process group.
  If stuck: TLPI ch. 44
- [ ] **M5: show it off.** A short demo script or recording of your shell doing real work; jot down the bugs that bit you in `notes/`.

Code lives on the VM in `~/labs/shlab-handout/`; copy `tsh.c` back here when you finish each milestone.
