# infra-path

My self-study path to infrastructure software engineering: Linux → C and computer systems → concurrency → networking → distributed systems → production & platform. Goal: conversational across systems, infra and platform, then deep dives by interest. I prefer spiral learning. I revisit fundamentals in new projects, going deeper each time.

- [roadmap.md](roadmap.md): the plan (7 overlapping stages, 12–18 months at 2 hrs/day, 5 days/week)
- [stage-1-shell/](stage-1-shell/): build a Unix shell, the current stage
- [stage-2-csapp/](stage-2-csapp/): CMU 15-213 / CS:APP labs
- [career/](career/): [career interests quiz](career/interests.md), target job postings and resume bullets

## Local reference books

Tutors can consult books in `~/repos/eng-reading/` when a project raises a question. Check there before asking for an upload. Michael Kerrisk’s *The Linux Programming Interface* (TLPI) is at `~/repos/eng-reading/Linux/The Linux Programming Interface-Michael Kerrisk.pdf`.

### Local books by stage

Paths below are relative to `~/repos/eng-reading/`. Use these when a project raises a question. There's no assigned reading.

- **[Stage 2](stage-2-csapp/README.md).** Use the local Global Edition of [CS:APP](https://csapp.cs.cmu.edu/3e/home.html) for now (`general/Computer Systems A Programmers Perspective (3rd).pdf`). Chapters 3, 7 and 9 cover assembly, linking and memory allocation.
- **Stages 2–3.** Use `general/Operating Systems - Three Easy Pieces.pdf` for memory allocation, locks and condition variables.
- **Stages 2–4 and 6.** Use `Go/The.Go.Programming.Language.pdf` for the CLI, worker pool and echo server. Revisit chapter 11 for tests, benchmarks and profiling.
- **Stages 3–4.** Use chapter 4 of `Go/Concurrency in Go.pdf` when a worker stays blocked after cancellation. Check which goroutines exit when a client disconnects.
- **Stage 4.** Start with `general/Beej - Guide to Network Programming.pdf`, sections 5.7 and 6.1–6.2. Compare what happens when a TCP peer closes its connection with the shell experiment where a pipe reader waited for EOF.
- **Stage 4.** Use Adam Woodbeck’s *Network Programming with Go* in `Go/` for the Go server, especially connection deadlines and cancellation when a client is slow.
- **Stage 5.** Use `general/Understanding Distributed Systems 2nd edition.pdf` for leader election and `general/Designing Data Intensive Applications.pdf` for storage, replication and consensus.

### Optional books to add

Check `~/repos/eng-reading/` again before requesting a copy.

1. **Stages 4 and 6 · [Systems Performance: Enterprise and the Cloud](https://www.brendangregg.com/systems-performance-2nd-edition-book.html), 2nd ed.** by Brendan Gregg. Use it to investigate rising latency under load and measure whether a fix helped.
2. **Stage 4 · [Let’s Go Further](https://lets-go-further.alexedwards.net/)** by Alex Edwards. First choice for an additional Go book. Use it for the PostgreSQL API, connection pool metrics and graceful shutdown.

For later projects, [Release It!](https://pragprog.com/titles/mnee2/release-it-second-edition/) covers failure drills, [Kubernetes in Action](https://www.manning.com/books/kubernetes-in-action-second-edition) supports the deployment CLI, and [Database Internals](https://www.databass.dev/) is useful for the optional storage engine.

Online practice includes [Kurose and Ross’s Wireshark labs](https://gaia.cs.umass.edu/kurose_ross/wireshark.php) for inspecting TCP traffic and [The Site Reliability Workbook](https://sre.google/workbook/table-of-contents/) for turning a service objective into an alert.

## Progress

**Current:** Stage 1 · M4 pipes in progress. [tsh.c](stage-1-shell/m4/tsh.c) runs two commands through a pipe and records both PIDs in one job. The prompt can return while the second child is still running.
**Next step:** In `getjobpid()`, find the job by either child's PID. In `sigchld_handler()`, remove the exited PID from the array and delete the job only when the last child exits. Test both exit orders with `/bin/echo hello | /bin/sleep 2` and `/bin/sleep 2 | /bin/true`.

- 2026-11-23: Week 0: x86-64 VM on GCP, gcc/gdb/make/valgrind, CS:APP lab handouts
- 2026-11-25: Roadmap created; repo set up
- 2026-11-30: CS:APP ch. 2 (data representation) first pass; switched to build-first order (shell before CS:APP labs)
- 2026-12-01: M0 done: fork/exec/wait programs and a mini shell with `cd` and `exit` built-ins ([stage-1-shell/m0/](stage-1-shell/m0/))
- 2026-12-01: Neovim + clangd on the VM; roadmap made lean (12 months) and job-focused, checked against 19 Bay Area infra/platform postings
- 2026-12-02: Watched `tshref` (fg/bg, Ctrl-Z, jobs). Added M0.5 bridge after finding a gap between M0 and Shell Lab, and finished it: `&` in mini.c, made and inspected a zombie, `kill -STOP/-CONT/-INT` by hand, first SIGINT handler (`catch.c`), SIGCHLD reaper in mini.c
- 2026-12-02: Found and fixed the blocking-handler bug (`waitpid(-1, NULL, 0)` froze mini until `sleep 30` ended → `WNOHANG`); saw why main and the handler racing to reap leads to tsh.c's design (only the handler reaps)
- 2026-12-03: M1 started: learned the trace driver (`make testNN` vs `make rtestNN`); wrote `eval` v1 (parseline, fork, execve, exit on failure, temporary waitpid) and the `quit` built-in. Traces 01–03 pass ([stage-1-shell/m1/](stage-1-shell/m1/))
- 2026-12-04: trace04 passes: `eval` adds every job to the table (FG/BG state), prints `[jid] (pid) cmdline` for background jobs, and deletes foreground jobs after `waitpid`. Fixed hidden bugs: `addjob` returns 1, not the jid (→ `pid2jid`); a finished `echo` job stayed in the table; delete before wait; state 0/1 vs `FG`/`BG`. Clarified that `fork` returns the child's PID to the parent and 0 to the child
- 2026-12-07: trace05 passes: `jobs` built-in (`listjobs`, return 1 so `eval` doesn't fork). Used `jobs` to find that finished background jobs stayed in the table as zombies; fixed with a first `sigchld_handler` (`waitpid(-1, NULL, WNOHANG)` + `deletejob`). Clarified `strcmp` 0 vs `builtin_cmd` 0, why built-ins can't be separate programs, and that `Signal()` registers the handler once
- 2026-12-08: Only the handler reaps now. Showed the race with debug prints: `eval`'s `waitpid` won normally (handler got `-1`/`ECHILD`, or `0` with a background job alive) and the handler won after a `sleep(1)` in `eval`. Replaced `eval`'s `waitpid` + `deletejob` with `waitfg`, a loop on `fgpid(jobs) == pid` with `sleep(1)`. Traces 01–05 still match `tshref`. Clarified: `WNOHANG` means "don't block" (pid / 0 / -1), foreground is the one job the shell waits for (not the only child), what "the prompt" is, and that the kernel's process list and tsh's job table are separate (no `deletejob` → `waitfg` hangs)
- 2026-12-09: trace06 and trace07 pass (Ctrl-C). `sigint_handler` forwards SIGINT to the foreground job (`fgpid` + `kill`); confirmed with `time make test06` (2 s, not 4). `sigchld_handler` now reads `status` and prints `Job [jid] (pid) terminated by signal N` only when `WIFSIGNALED`. Clarified: SIGCHLD is the news that a child ended for any reason, not the cause (echo showed a junk "killed by 0"); `waitpid` is what removes the zombie from the kernel's list while `deletejob` only touches tsh's own table; `&` jobs are never in the foreground, so `fgpid` skips them
- 2026-12-11: trace08 (Ctrl-Z) nearly there: `sigtstp_handler` forwards SIGTSTP to the foreground job (saw `T` in `ps`); `sigchld_handler` uses `WNOHANG | WUNTRACED` and `WIFSTOPPED` to set the row to `ST` and keep it, so `waitfg` returns and `jobs` shows `Stopped`. Found why the test hung after `jobs`: the paused `myspin 5` kept the driver's pipe open and shared a process group with `make`; `setpgid(0, 0)` fixed the hang. Still open: the stopped message text and where `setpgid` sits. Clarified: `kill()` only sends a signal; a foreground job blocks the shell from reading the next line (`jobs` ran late, on an empty table); `jobs` is a built-in and never a job; `FG`/`BG`/`ST` live in tsh's table while running/paused lives in the kernel; `S` is sleeping, `T` is stopped
- 2026-12-14: trace08 and trace09 pass (traces 01–09 match `tshref`). trace08: the stopped message now uses `WSTOPSIG` (`stopped by signal 20`), and `setpgid(0, 0)` moved inside the child's `if (pid == 0)` block so only the child changes group. trace09: `bg` built-in. `builtin_cmd` hands over to `do_bgfg`, which turns `%2` into 2 (`atoi(&argv[1][1])`), finds the row (`getjobjid`), sends `SIGCONT`, sets the row to `BG` and prints `[jid] (pid) cmdline` (Claude added that print line on request). Clarified: `status` holds different fields for killed and stopped children, so `WTERMSIG` on a stopped child gives junk (127); signal numbers (SIGINT 2, SIGTSTP 20); inside `if (pid == 0)` is the child and after it is the parent; a string is passed as the address of its first char and `atoi` reads until the first non-digit; `getjobjid` returns the address of the real row, so it needs `struct job_t *` and `->`; `SIGINT` sent to a stopped process waits until it's continued; the kernel's state and tsh's table are updated separately
- 2026-12-15: Finished M1. Both `bg` and `fg` send `SIGCONT`. Setting `FG` before calling `waitfg` makes the shell wait until the job stops or exits. Rechecked trace09 and verified trace10 showed a stopped job after Ctrl-Z and an empty table after the second `fg`. Kept the shared print by choice, so trace10 has two extra lines compared with `tshref`. Revisit this for M2's output checks.
- 2026-12-21: Started M2 ([snapshot](stage-1-shell/m2/tsh.c)). Verified traces 11–13 with `ps`. Ctrl-C, Ctrl-Z and `SIGCONT` now reach the whole job through its negative process group ID. Trace14 completes without crashing. `fg` and `bg` check for missing arguments and failed lookups and accept both PIDs and %jobids. Confirmed `fg` with a live PID. Still open: `atoi` accepts partial numbers like `5a`, error messages differ from `tshref`, and `fg` prints an extra line.
- 2026-12-22: Trace 15 matched job behavior after moving the print into `bg`. Trace 16 matched apart from PIDs. Blocked `SIGCHLD` around `fork` and job registration, restored both masks, and looped over `waitpid`. Paused the shell until three children became zombies, then verified that resuming it cleared all three and left `jobs` empty.
- 2026-12-23: Verified job behavior against `tshref.out` for all 16 traces. Error wording differs in 14 and 15. Practiced `open`, `dup2` and `close` in [redirect.c](stage-1-shell/m0/redirect.c), then implemented `>` and `>>` in [tsh.c](stage-1-shell/m3/tsh.c). Verified overwrite, append and normal terminal output in one session.
- 2026-12-24: Finished M3 in [tsh.c](stage-1-shell/m3/tsh.c). Added `<` and fixed `>>` by saving the output filename for append. Verified that `cat` read `hello world`, `>` replaced existing text, `>>` kept both lines, and the next command printed to the terminal.
- 2026-12-28: Started M4 in [pipes.c](stage-1-shell/m0/pipes.c). Created a pipe before `fork` so the child could send `hello` to the parent. Saw `read` block until the child wrote. In a second-read experiment, the parent hung after the child exited because it still held a write end open. Closing that end let the second read return 0 (EOF).
- 2026-12-29: Built `/bin/echo hello | /usr/bin/wc -c` in [pipes.c](stage-1-shell/m0/pipes.c) with one child per command. Used `strace` to spot that the writer closed its pipe end before `dup2`. After the fix, `wc` printed `6`. The parent closed both ends before waiting and reaped both children, even though `echo` exited first.
- 2026-12-30: Added a two-command pipeline to [tsh.c](stage-1-shell/m4/tsh.c). Closing both pipe ends in the parent after the second fork let `wc -c` print `6` before the shell exited. Verified the shared process group with `ps` and both PIDs in one job with `gdb`.

Update this at the end of each session: current milestone, next step, and a dated line for anything finished.

## Dev environment

Labs run on an x86-64 Ubuntu 24.04 VM on GCP (the Mac is Apple Silicon).

Shortcuts (fish functions in `~/dotfiles/fish/config.fish`):

```sh
vm-start    # start the VM if it's stopped, then SSH in
vm-stop     # stop the VM when done (only the disk is billed while stopped)
vm-status   # RUNNING or TERMINATED (stopped)
```

Without the shortcuts:

```sh
gcloud compute instances start csapp --project=csapp-lab-19b7b1 --zone=us-central1-a
gcloud compute ssh csapp --project=csapp-lab-19b7b1 --zone=us-central1-a
gcloud compute instances stop csapp --project=csapp-lab-19b7b1 --zone=us-central1-a  # when done
```

The VM has Neovim 0.11 with the NvChad config from `~/dotfiles/nvim` (plus `clangd` for C), gcc, gdb, make, valgrind and gcc-multilib.

## Note on lab solutions

CMU asks that CS:APP lab solutions not be posted publicly. Keep this repo private if it holds lab code.
