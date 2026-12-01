# infra-path

My self-study path to infrastructure software engineering: Linux → C and computer systems → concurrency → networking → distributed systems → production & platform. Goal: conversational across systems, infra and platform, then deep dives by interest.

- [roadmap.md](roadmap.md): the plan (7 stages, ~12 months at 2 hrs/day, 5 days/week)
- [stage-1-shell/](stage-1-shell/): build a Unix shell, the current stage
- [stage-2-csapp/](stage-2-csapp/): CMU 15-213 / CS:APP labs
- [career/](career/): target job postings and resume bullets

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
