# Learning infrastructure engineering

I want to build tools that make other developers’ work easier. To get there, I’m learning how software runs on Linux, how services communicate, and how teams keep those services running when things go wrong.

I’m exploring systems, infrastructure, and platform engineering before choosing where to specialize. My goal at each stage is to build something that works, explain the trade-offs I made, and track down a failure I can reproduce.

## What I’m building now

I’m writing a [Unix shell in C](stage-1-shell/). It runs foreground and background jobs, handles Ctrl-C and Ctrl-Z, and redirects input and output. I’m now working on pipelines.

One of my first pipe experiments hung after the child process exited. The parent had read the message, so why was it still waiting for more? It turned out the parent had kept its own copy of the pipe’s write end open. Once I closed it, the next read returned zero, signaling the end of the stream.

My current bug is easier to see with a two-second test.

```sh
/bin/echo hello | /bin/sleep 2
```

`echo` finishes almost immediately. My shell can show the prompt again while `sleep` is still running. I’m working on how to track both processes as one foreground job so the shell waits for both to finish, whichever exits first.

## Learning roadmap

| Stage | Project | What I want to understand |
| --- | --- | --- |
| 1 · Linux | Unix shell in C · **In progress** | How processes share data and respond to signals |
| 2 · [Computer systems](stage-2-csapp/) | Memory allocator in C | How a program finds, uses, and reuses memory |
| 3 · Concurrency | Worker pools in C and Go | How workers share tasks without losing or duplicating work |
| 4 · Networking | Go service backed by PostgreSQL | How a request travels through a service and where it slows down |
| 5 · Distributed systems | Replicated key-value store | How machines agree on updates when a node fails |
| 6 · Platform engineering | Deployment CLI for the Stage 4 service | How to help developers deploy, diagnose failures, and roll back safely |
| 7 · Open source | A contribution to etcd | How to reproduce a bug, test a fix, and work with maintainers |

## How I learn

I start with a small program, predict what it will do, and run it. When the result surprises me, I use tools like `strace` and `gdb` to find out where my understanding broke down.

I revisit the same ideas as the projects get larger. When I build a TCP server, I’ll come back to a question I first encountered with pipes. How does a program know when the other side is done sending data?
