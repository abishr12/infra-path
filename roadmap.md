# Infra Software Engineer Roadmap

Lean 12-month plan: systems foundations → distributed systems → production & platform.

**Objective:** be conversational across systems, infra and platform engineering: able to explain how things work, discuss trade-offs, and point to something you built in each area. Then go deep on whatever grabs your interest (see [Deep dives](#deep-dives)).

**Build first.** Every stage starts with the project, split into milestones. Books and lectures are references: reach for them when you're stuck or something surprises you, not up front. Advance on proficiency, not the calendar.

**Breadth check.** Each stage ends with a "Conversational in" list. You're ready to move on when you can talk through each item out loud for a few minutes, using your own project as the example.

**Job-focused.** Every stage also has:
- **On the job:** where this shows up in real infra and platform work
- **Debug drill:** break something on purpose, then diagnose it with the tools you'd use in production. Interviewers ask "how would you debug…?" constantly.

**Production habits.** From Stage 4 on, every project ships the way real services do. These were the most-requested skills across 19 Bay Area infra/platform postings (2026-12-01):
- **Tests:** unit and integration tests, run by CI on every push
- **Observability:** Prometheus metrics from day one; OpenTelemetry traces once there's more than one service
- **Design doc:** goals, alternatives considered, trade-offs, and what you'd do next

## Career track (runs alongside every stage)

- **Now:** collect 10–15 target job postings in [career/job-postings.md](career/job-postings.md); review the plan against what they ask for. Repeat every ~3 months.
- **Portfolio:** each of your own projects gets a clean public repo: README, how to run it, and its design doc. Lab code (CS:APP, MIT 6.5840) stays private, as the courses ask; for those, publish the design doc instead of code.
- **Resume bullets:** draft 1–2 at the end of each stage in [career/resume-bullets.md](career/resume-bullets.md), so they're ready when you apply.
- **Interview practice:** 1 coding problem/week from month 3; add 1 system design topic/week from month 6.

## Daily pace

- **Target:** 2 hours, 5 days a week (~10 hrs/week). Two rest days are part of the plan.
- **Goal per session:** finish one small step: one program, one function, one passing test, or one bug understood. Stop at a working state, not mid-bug.
- **Minimum day:** on busy days, 30 minutes counts: rerun something, read your last change, or write down the next step.
- **End of each session:** sync code to the repo, note the next step in the stage's notes, stop the VM.
- **Weekly check:** ~10 hours and visible milestone progress. Missing a day doesn't count against you; only the week does.
- **Timeline:** ~500 hours total. Falling behind slips the dates, not the plan.

## 1. Linux systems programming — months 1–2
- **Build:** Unix shell: job control via CS:APP Shell Lab (tshlab) and its trace tests, then redirection and pipes
- **Milestones:** fork/exec/wait warm-up → Shell Lab core → signals (all 16 traces) → redirection → pipes → demo
- **Conversational in:** processes, fork/exec/wait, exit codes, signals, process groups and job control, file descriptors, pipes, what a shell actually does
- **On the job:** why a container's process ignores Ctrl-C (PID 1 and signals); why Kubernetes sends `SIGTERM` before `SIGKILL` and how services shut down gracefully; exit codes in CI scripts and Kubernetes (137 = killed); zombie and orphan processes
- **Debug drill:** a process hangs: find it with `ps`/`top`, see what it's stuck on with `strace -p` and `/proc/<pid>`, kill it cleanly. Then create a zombie on purpose and find it.
- **If stuck:** *The Linux Programming Interface* (TLPI), CS:APP ch. 8

## 2. C & computer systems — months 3–4
- **Build:** working memory allocator (Malloc Lab)
- **Milestones:**
  1. Bomb Lab: defuse a binary by stepping through its assembly in gdb; learn x86-64 as you go
  2. Linking, light (1–2 days): build a shared library, poke at it with `nm`/`objdump`, write an `LD_PRELOAD` wrapper that logs `malloc`/`free`
  3. Malloc Lab: implicit free list → explicit free list; pass every trace, debug with gdb and valgrind
- **Conversational in:** stack vs. heap, how a function call works in assembly, what a segfault is, static vs. dynamic linking, virtual memory and pages (at the level Malloc Lab needs), how `malloc` works, two's complement and endianness when they show up in gdb
- **On the job:** reading a crash's stack trace or core dump; memory leaks and OOM kills; "cannot open shared object file" and glibc-version errors when deploying binaries; why services swap in allocators like jemalloc
- **Debug drill:** a program segfaults: get a core dump and find the bad line in gdb. Find a leak with valgrind. Fix a missing-shared-library error with `ldd`.
- **If stuck:** CS:APP ch. 3 (machine code), ch. 7 (linking), ch. 9.9 (dynamic memory allocation); CMU 15-213 lectures; ch. 2 when bits or integers bite
- **Go on the side (from month 3):** small programs a few times a week: a CLI tool, a file walker, a JSON log parser. Reference: *The Go Programming Language* (Donovan & Kernighan) ch. 1–7; the official Go docs for generics and modules, which postdate the book; *Learn Go with Tests* for testing habits. Go appears in 11 of 19 target postings.

## 3. Concurrency — month 5
- **Build:** thread pool with a bounded work queue
- **Milestones:**
  1. Break it: several threads increment a shared counter; watch the total come out wrong
  2. Fix it with a mutex; measure what the lock costs
  3. Bounded producer/consumer queue with condition variables
  4. Thread pool on top of the queue, with clean shutdown; quiet under ThreadSanitizer
- **Conversational in:** threads vs. processes, race conditions, mutexes, condition variables, deadlock, why concurrency bugs are hard to reproduce
- **On the job:** worker pools and queues in every backend service; services that hang under load (deadlock) or corrupt data under load (races); Go's race detector in CI
- **Debug drill:** a service hangs: dump every thread's stack (`gdb`, `thread apply all bt`) and spot the deadlock. Find a data race with ThreadSanitizer.
- **If stuck:** OSTEP concurrency chapters; TLPI ch. 29–33 (POSIX threads)
- **Go:** rebuild the thread pool in Go with goroutines and channels and compare it with the C version. Reference: *The Go Programming Language* ch. 8–9 (goroutines, channels, concurrency).

## 4. Network programming — month 6
- **Build:** concurrent TCP server → minimal HTTP server, in Go. Go is the main language from here on.
- **Milestones:**
  1. Echo server for one client; talk to it with `nc`
  2. Many clients at once with goroutines
  3. Minimal HTTP/1.1: serve static files to `curl` and a browser
  4. Tests: unit tests for the parser, integration tests against a running server, GitHub Actions running both
  5. Metrics: a Prometheus `/metrics` endpoint (requests, errors, latency histogram)
  6. Load-test it with k6; watch it with `ss`, `tcpdump` and your own metrics
- **Conversational in:** TCP vs. UDP, sockets, the TCP handshake, what happens when you type a URL (DNS → TCP → TLS → HTTP), blocking vs. event-driven servers (`epoll`), latency vs. throughput
- **On the job:** "the service is unreachable" tickets; DNS problems; timeouts vs. connection refused; load balancers and health checks; expired TLS certificates
- **Debug drill:** connections are failing: diagnose with `ss`, `curl -v`, `dig` and `tcpdump`, and tell apart connection refused, timeout and DNS failure.
- **If stuck:** Beej's Guide to Network Programming; *Network Programming with Go*; RFC 9112 for HTTP/1.1; Prometheus Go client docs
- ✅ Start selective applications (backend / infra-leaning roles)

## 5. Distributed systems — months 7–9
- **Build:** Raft-backed KV store passing the MIT 6.5840 lab tests (the labs are in Go)
- **Milestones:** MapReduce → Raft leader election → log replication → persistence → snapshots → fault-tolerant KV service on top → gRPC + Protobuf client API in front of it, with integration tests that kill nodes mid-request
- **Conversational in:** replication, leader election, consensus, the CAP trade-off, consistency models, partitions and failure handling, how etcd and similar systems stay correct; gRPC and Protobuf; storage basics (B-trees vs. LSM trees) from DDIA ch. 3
- **On the job:** etcd stores every Kubernetes cluster's state; why losing quorum takes a cluster down; leader elections and split brain; retries, timeouts and idempotency in any service that calls another
- **Debug drill:** kill nodes and partition the network under your KV store; explain what clients see and why; rebuild the timeline from the logs.
- **If stuck:** the extended Raft paper and the 6.5840 lecture notes/videos; *Designing Data-Intensive Applications* (Kleppmann): storage (ch. 3), replication (ch. 5), faults (ch. 8), consensus (ch. 9); grpc.io Go quick start

## 6. Production & platform — months 10–11
- **Build:** a Kubernetes operator for the KV store (Go + kubebuilder): a `KVCluster` resource that creates pods, forms the Raft cluster, and replaces failed members; deployed via your own pipeline, with metrics
- **Milestones:**
  1. Container internals by hand: a toy container with `unshare` (namespaces), cgroups and `chroot`
  2. Containerize the KV store; run it on a local cluster (kind)
  3. Observe it: Prometheus metrics and Grafana dashboards, OpenTelemetry traces across nodes, one SLO with an alert; break things and watch
  4. Profile it: `pprof`/`perf` and a flame graph; fix one bottleneck and record before/after numbers
  5. CI/CD: GitHub Actions that test, build an image and push it to a registry; Argo CD deploys from git
  6. Secure it: Kubernetes RBAC, secrets, and mTLS between KV nodes
  7. Database drill: run PostgreSQL with an operator (CloudNativePG), kill the primary, watch failover; back up and restore
  8. Terraform: recreate the `csapp` VM as code
  9. The operator
- **Conversational in:** what a container really is, Kubernetes building blocks (pods, deployments, services, controllers), the operator pattern, infrastructure as code, CI/CD and GitOps, observability (metrics, logs, traces, SLOs and alerts), how to find a performance bottleneck, RBAC/secrets/mTLS, database failover and backups
- **On the job:** this stage is the day job: deploys and rollbacks, dashboards and alerts, on-call, reviewing infrastructure-as-code changes
- **Debug drill:** a pod in `CrashLoopBackOff`, a pod `OOMKilled`, a bad deploy rolled back through git, a latency spike traced from a dashboard to a flame graph, a failed Postgres primary. Write a short postmortem for one of them.
- **If stuck:** *Kubernetes Up & Running*; Kubernetes docs; the Kubebuilder book; OpenTelemetry docs; CloudNativePG docs; *Systems Performance* (Gregg), USE method chapter; Google SRE book chapters on SLOs and postmortems
- Start Stage 7's open-source contribution in parallel: reviews take weeks
- No certs needed

## 7. Open source & interviews — month 12
- **Build:** merged bug fix or test improvement in etcd (Go + Raft — direct fit)
- **Milestones:** build and run the project locally → reproduce an open "good first issue" → fix it with a test → get the PR merged
- **On the job:** finding your way around a large codebase you didn't write, code review, writing tests other people depend on
- **Interview prep:** mock interviews: coding, Linux and debugging scenarios ("a service is slow, what do you check?"), concurrency, networking, system design; explain each of your projects in 2 minutes and in 20
- ✅ Apply broadly

## Deep dives

After the 12 months, or earlier if something grabs you, pick an area and go deeper. Each builds on a project you'll already have.

- **Low-level systems:** CS:APP Data Lab, Attack Lab and full linking (ch. 7); virtual memory in depth (CS:APP ch. 9, OSTEP); MIT 6.1810 (xv6 kernel); segregated-list allocator
- **Networking:** C version of the server, `epoll` event loop (TLPI ch. 56–63), CS:APP Proxy Lab, TLS internals, eBPF
- **Production networking:** BGP and routing (run a small lab with FRR), iptables/nftables, Kubernetes networking and CNIs, Envoy
- **AI / GPU infrastructure:** serve a model on Kubernetes (vLLM or KServe), GPU scheduling and node pools, batching and autoscaling for inference, NCCL and RDMA basics. 7 of 19 target postings touch this.
- **Performance:** *Systems Performance* (Gregg) in full, sanitizers, CPU caches (CS:APP ch. 6 + Cache Lab)
- **Distributed systems & storage:** the rest of DDIA, a storage engine (LSM tree) from scratch, more 6.5840 labs (sharded KV)
- **Platform:** Terraform in depth (real clusters and networking), Helm, service mesh, Backstage / internal developer platforms
- **Languages:** Rust, C++
- **Container runtimes:** build a minimal runtime (namespaces, cgroups, overlayfs, OCI)
