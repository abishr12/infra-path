# infra-path

My self-study path to infrastructure software engineering: C and computer systems → Linux → concurrency → networking → distributed systems → performance → production & platform.

- [roadmap.md](roadmap.md): the full plan (8 stages, ~15–16 months at ~10 hrs/week)
- [stage-1-shell/](stage-1-shell/): build a Unix shell, the current stage
- [stage-2-csapp/](stage-2-csapp/): CMU 15-213 / CS:APP labs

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
