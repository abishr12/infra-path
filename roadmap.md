# Infra Software Engineer Roadmap

Flexible 12–18 month plan covering both infrastructure and developer platforms before specialization.

**Objective:** be conversational across systems, infra and platform engineering: able to explain how things work, discuss trade-offs, and point to something you built in each area. Then go deep on whatever grabs your interest (see [Deep dives](#deep-dives)).

**Build first.** Every stage starts with the project, split into milestones. Books and lectures are references: reach for them when you're stuck or something surprises you, not up front. Advance on proficiency, not the calendar.

**Spiral learning.** Learn enough to solve the problem in front of you. When an idea returns, connect it to the earlier project and explore what changes.

- Follow a file descriptor from shell redirection to pipes to TCP sockets. Each time, predict what happens when one process closes it.
- Revisit the shell’s race over which code reaps a child when building the thread pool. What happens if two workers try to take the same task?
- Build on shell signals when deploying the Go service. What should happen to requests in flight when the service receives `SIGTERM`?

**Breadth check.** Use each stage’s topic list as a guide. Explain a decision from your project, where the idea might apply next and how you’d investigate anything you’ve forgotten. Revisit gaps when they get in the way.

**Job-focused.** Every stage also has:
- **On the job:** where this shows up in real infra and platform work
- **Debug drill:** break something on purpose, then diagnose it with the tools you'd use in production. Interviewers ask "how would you debug…?" constantly.

**Production habits.** Start tests and CI with Go in Stage 2. From Stage 4 onward, add observability and design docs.
- **Tests:** unit and integration tests, run by CI on every push
- **Observability:** Prometheus metrics from day one; OpenTelemetry tracing in Stage 6
- **Design doc:** goals, alternatives considered, trade-offs, and what you'd do next

## Career track (runs alongside every stage)

- **Now:** collect 10–15 target job postings in [career/job-postings.md](career/job-postings.md); review the plan against what they ask for. Repeat every ~3 months.
- **Portfolio:** each of your own projects gets a clean public repo: README, how to run it, and its design doc. Lab code (CS:APP, MIT 6.5840) stays private, as the courses ask; for those, publish the design doc instead of code.
- **Resume bullets:** draft 1–2 at the end of each stage in [career/resume-bullets.md](career/resume-bullets.md), so they're ready when you apply.
- **Interview practice:** 1 coding problem/week from month 3; add 1 system design topic/week from month 6.

## Daily pace

- **Target:** 2 hours, 5 days a week (~10 hrs/week). Two rest days are part of the plan.
- **Goal per session:** finish one small step: one program, one function, one passing test, or one bug understood. If a bug is still open, save a reproduction and your next prediction.
- **Minimum day:** on busy days, 30 minutes counts: rerun something, read your last change, or write down the next step.
- **End of each session:** sync code to the repo, note the next step in the stage's notes, stop the VM.
- **Weekly check:** ~10 hours and visible milestone progress. Missing a day doesn't count against you; only the week does.
- **Independent practice:** Occasionally try a new feature or debug a failure before asking for hints. Use documentation freely and work this into regular project sessions.
- **Timeline:** Allow 12–18 months. Treat month ranges as estimates. Practice, interviews and open source all fit within the same weekly hours.

## Optional practice from the local books

Pick one exercise when it connects to a bug or a question from the project. Books are in `~/repos/eng-reading/`.

**The tutor makes the readiness call.** Before each exercise, compare its prerequisites with what the learner has already explained, built or debugged independently. Give credit for demonstrated skills. Where the evidence is thin, ask for one prediction or explanation at a time and wait for the answer. If a gap surfaces, work through a smaller example and check again with a variation.

Offer the exercise when you’re confident the learner can reason about the key behavior, make a first attempt and investigate a failure on their own. Say why you think they’re ready. Looking up syntax is fine. Leave the design and code to them.

| When | Exercise or experiment |
| --- | --- |
| After the shell demo | [TLPI 44-1 · Two-way pipes](stage-1-shell/README.md#optional-practice-after-the-demo). Which open descriptors can keep a reader waiting? |
| Stage 2, before Malloc Lab | *Operating Systems: Three Easy Pieces*, ch. 14, code homework Q4. Leave one allocation unfreed in a tiny program. Compare a normal run with Valgrind’s leak report, then fix it and rerun. |
| Stage 3, when the shared counter loses updates | Adapt TLPI 30-1. Log the thread ID and counter on each iteration. Compare runs with and without logging. Does a correct total on one run rule out a race? |
| Stage 4, once the TCP echo server works | Adapt *The Go Programming Language* 8.3. Have a client finish sending input and keep reading until the last echo arrives. How does that compare with closing one pipe in 44-1? |
| Stage 5, after the first Raft election | Experiment based on *Understanding Distributed Systems*, 2nd ed., §9.1. Stop the leader in a three-node test. Predict the next term and use the logs to explain which votes elected the replacement. |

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
- **Go on the side (from month 3):** small programs a few times a week: a CLI tool, a file walker, a JSON log parser. Write tests for normal and error cases and run `go test ./...` in GitHub Actions on every push. Reference: *The Go Programming Language* (Donovan & Kernighan) ch. 1–7; the official Go docs for generics and modules, which postdate the book; *Learn Go with Tests* for testing habits. Go appears in 11 of 19 target postings.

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

## 4. Networking & service engineering — months 6–7
- **Build:** concurrent TCP server → minimal HTTP server → public Go service backed by PostgreSQL. Go is the main language from here on.
- **Milestones:**
  1. Echo server for one client; talk to it with `nc`
  2. Many clients at once with goroutines
  3. Minimal HTTP/1.1: serve static files to `curl` and a browser
  4. Tests: unit tests for the parser, integration tests against a running server, GitHub Actions running both
  5. Add a small API with Go’s `net/http` and PostgreSQL. Write SQL, test a transaction rollback, and compare query plans before and after adding an index with `EXPLAIN ANALYZE`.
  6. Build a Docker image. Automate testing, image builds and deployment to a local Kubernetes cluster (kind). Add a readiness check.
  7. Graph Prometheus request rates, errors and latency in Grafana. Load-test with k6 and vary the database connection pool size. Compare latency with pool wait times and inspect connections with `ss` and `tcpdump`.
  8. Deploy a broken version, detect the failure and roll back. Publish the service with setup instructions, a design doc and a short incident report.
- **Conversational in:** TCP vs. UDP, sockets, DNS → TCP → TLS → HTTP, blocking vs. event-driven servers, latency vs. throughput, indexes, transaction isolation, connection pools, containers, health checks and rollbacks
- **On the job:** "the service is unreachable" tickets; DNS problems; timeouts vs. connection refused; load balancers and health checks; expired TLS certificates
- **Debug drill:** connections are failing: diagnose with `ss`, `curl -v`, `dig` and `tcpdump`, and tell apart connection refused, timeout and DNS failure.
- **If stuck:** Beej's Guide to Network Programming; *Network Programming with Go*; RFC 9112 for HTTP/1.1; Prometheus Go client docs
- Start selective applications around month 6 for backend, infrastructure and platform roles.

## 5. Distributed systems — months 8–10
- **Build:** Raft-backed KV store passing the MIT 6.5840 lab tests (the labs are in Go)
- **Milestones:** MapReduce → Raft leader election → log replication → persistence → snapshots → fault-tolerant KV service on top → gRPC + Protobuf client API in front of it, with integration tests that kill nodes mid-request
- **Conversational in:** replication, leader election, consensus, the CAP trade-off, consistency models, partitions and failure handling, how etcd and similar systems stay correct; gRPC and Protobuf; storage basics (B-trees vs. LSM trees) from DDIA ch. 3
- **On the job:** etcd stores every Kubernetes cluster's state; why losing quorum takes a cluster down; leader elections and split brain; retries, timeouts and idempotency in any service that calls another
- **Debug drill:** kill nodes and partition the network under your KV store; explain what clients see and why; rebuild the timeline from the logs.
- **If stuck:** the extended Raft paper and the 6.5840 lecture notes/videos; *Designing Data-Intensive Applications* (Kleppmann): storage (ch. 3), replication (ch. 5), faults (ch. 8), consensus (ch. 9); grpc.io Go quick start

## 6. Production & platform — months 11–13
- **Build:** a self-service Go CLI that lets another developer deploy and operate the Stage 4 service on Kubernetes.
- **Milestones:**
  1. Explore container isolation with namespaces, cgroups and `chroot`. Compare what a process can see inside and outside the container.
  2. Describe a test VM in Terraform and review the plan. Set up Kubernetes RBAC and secrets for the service.
  3. Implement `platform deploy`, `status`, `logs` and `rollback`. Show actionable errors when a rollout fails. Test the workflow from a clean setup using only the README.
  4. Trace requests with OpenTelemetry, define one service-level objective and trigger an alert under load.
  5. Use `pprof` or `perf` to find a bottleneck. Record before and after measurements under the same load.
- **Conversational in:** isolation, pods, deployments, services, controllers, infrastructure as code, access control, self-service APIs, safe rollouts, traces, alerts and profiling
- **On the job:** give developers a reliable way to ship changes and diagnose failures without platform team intervention.
- **Debug drill:** trigger a crash loop or memory limit failure. Use the CLI and dashboards to identify the cause, restore service and write a short postmortem. Improve one confusing CLI message based on the incident.
- **If stuck:** Kubernetes docs, OpenTelemetry docs, *Systems Performance* (USE method), Google SRE book chapters on SLOs and postmortems

## 7. Open source & interviews — overlaps Stage 6

- **Build:** merged bug fix or test improvement in etcd (Go + Raft — direct fit)
- **Milestones:** build and run the project locally → reproduce an open "good first issue" → fix it with a test → get the PR merged
- **On the job:** finding your way around a large codebase you didn't write, code review, writing tests other people depend on
- **Interview prep:** mock interviews: coding, Linux and debugging scenarios ("a service is slow, what do you check?"), concurrency, networking, system design; explain each of your projects in 2 minutes and in 20
- ✅ Apply broadly

## Deep dives

After the core stages, or earlier if something grabs you, pick an area and go deeper. Each builds on a project you'll already have.

- **Low-level systems:** CS:APP Data Lab, Attack Lab and full linking (ch. 7); virtual memory in depth (CS:APP ch. 9, OSTEP); MIT 6.1810 (xv6 kernel); segregated-list allocator
- **Networking:** C version of the server, `epoll` event loop (TLPI ch. 56–63), CS:APP Proxy Lab, TLS internals, eBPF
- **Production networking:** BGP and routing (run a small lab with FRR), iptables/nftables, Kubernetes networking and CNIs, Envoy
- **AI / GPU infrastructure:** serve a model on Kubernetes (vLLM or KServe), GPU scheduling and node pools, batching and autoscaling for inference, NCCL and RDMA basics. 7 of 19 target postings touch this.
- **Performance:** *Systems Performance* (Gregg) in full, sanitizers, CPU caches (CS:APP ch. 6 + Cache Lab)
- **Distributed systems & storage:** the rest of DDIA, a storage engine (LSM tree) from scratch, more 6.5840 labs (sharded KV)
- **Kubernetes operator:** use Kubebuilder to reconcile a `KVCluster` resource for the private Raft lab. Explore member replacement and mTLS between nodes.
- **Database operations:** run PostgreSQL with CloudNativePG, observe primary failover and verify a backup by restoring it.
- **Platform:** advanced GitOps with Argo CD, Terraform in depth (real clusters and networking), Helm, service mesh, Backstage / internal developer platforms
- **Languages:** Rust, C++
- **Container runtimes:** build a minimal runtime (namespaces, cgroups, overlayfs, OCI)
