# Infra Software Engineer Roadmap

C-first systems foundations → distributed systems → production & platform. ~15–16 months at ~10 hrs/week. Advance on proficiency, not the calendar: move on only when you can build, explain, test, and debug the stage's project.

**Build first.** Every stage starts with the project, split into milestones. Books and lectures are references: reach for them when you're stuck or something surprises you, not up front.

## 1. Linux systems programming — months 1–2
- **Build:** Unix shell: job control via CS:APP Shell Lab (tshlab) and its trace tests, then extend it with redirection and pipes
- **Milestones:** fork/exec/wait warm-up → Shell Lab core → signals (all 16 traces) → redirection → pipes → demo
- **If stuck:** *The Linux Programming Interface* (TLPI), CS:APP ch. 8; Linux System Programming (Udemy, Mohan M) optional — check reviews first

## 2. C & computer systems — months 3–4
- **Build:** working memory allocator (Malloc Lab)
- **Milestones:**
  1. Bomb Lab: defuse a binary by stepping through its assembly in gdb; learn x86-64 as you go
  2. Linking: build a static and a shared library, poke at them with `nm`, `objdump`, `readelf`; write an `LD_PRELOAD` wrapper that logs every `malloc`/`free` a real program makes
  3. Malloc Lab: implicit free list → explicit free list → (optional) segregated lists; pass every trace, debug with gdb and valgrind
- **If stuck:** CS:APP ch. 3 (machine code), ch. 7 (linking), ch. 9.9 (dynamic memory allocation); CMU 15-213 lectures; ch. 2 when bits or integers bite
- Optional: Data Lab, Attack Lab
- May run to ~3 months at 10 hrs/week (Malloc Lab is big); advance on proficiency

## 3. Concurrency & OS — months 5–6
- **Build:** thread pool with a bounded work queue
- **Milestones:**
  1. Break it: several threads increment a shared counter; watch the total come out wrong
  2. Fix it with a mutex; measure what the lock costs
  3. Bounded producer/consumer queue with condition variables
  4. Thread pool on top of the queue, with clean shutdown
  5. Run it under ThreadSanitizer and Helgrind until they're quiet
- **If stuck:** OSTEP concurrency chapters (locks, condition variables, semaphores, common bugs); TLPI ch. 29–33 (POSIX threads)
- ✅ Checkpoint: review target job postings; note language demand (Go / C++ / Rust)
- Start coding-interview practice: 1–2 problems/week from here on
- Start Go on the side by building small things: *Learn Go with Tests*; Tour of Go as a reference

## 4. Network programming — months 7–8
- **Build:** concurrent TCP server → HTTP server, in C and again in Go
- **Milestones:**
  1. Echo server for one client; talk to it with `nc`
  2. Many clients at once, using your Stage 3 thread pool
  3. Rewrite the core as an event loop on `epoll`; compare the two designs under load
  4. Minimal HTTP/1.1: serve static files to `curl` and a browser
  5. Load-test it with `wrk`; then port it to Go and compare
- **If stuck:** Beej's Guide to Network Programming; TLPI ch. 56–61 (sockets) and ch. 63 (`epoll`); RFC 9112 for HTTP/1.1
- Optional: CS:APP Proxy Lab (concurrent caching web proxy)
- ✅ Start selective applications (backend / infra-leaning roles)

## 5. Distributed systems — months 9–11
- **Build:** Raft-backed KV store passing the MIT 6.5840 lab tests (the labs are in Go)
- **Milestones:** MapReduce → Raft leader election → log replication → persistence → snapshots → fault-tolerant KV service on top
- **If stuck:** the extended Raft paper and the 6.5840 lecture notes/videos; *Designing Data-Intensive Applications* (Kleppmann) as a reference: replication (ch. 5), faults (ch. 8), consensus (ch. 9)

## 6. Performance — month 12
- **Build:** benchmark the HTTP server or KV store, fix a bottleneck, write up before/after
- **Milestones:**
  1. Load generator and baseline: throughput and p50/p99 latency
  2. Profile with `perf` and flame graphs (`pprof` for Go); trace syscalls with `strace`
  3. Find and fix one real bottleneck; re-measure
  4. Clean runs under ASan, UBSan and TSan
  5. Write-up: before/after numbers and what you changed
- **If stuck:** *Systems Performance* (Gregg): methodology (USE method), CPU and memory chapters; brendangregg.com

## 7. Production & platform — months 12–14
- **Build:** a Kubernetes operator for the KV store (Go + kubebuilder): a `KVCluster` resource that creates pods, forms the Raft cluster, and replaces failed members; deployed via your own pipeline, with metrics
- **Milestones:**
  1. Container internals by hand: build a toy container with `unshare` (namespaces), cgroups and `chroot`/overlayfs
  2. Containerize the KV store; run it on a local cluster (kind)
  3. Terraform: recreate the `csapp` VM, then a real cluster and its networking
  4. Deploy the KV store with a Service, DNS, TLS and Prometheus metrics; break things and watch the dashboards
  5. CI/CD: GitHub Actions that test, build an image, and push it to a registry
  6. GitOps: Argo CD deploys from git
  7. The operator
- **If stuck:** *Kubernetes Up & Running*; Kubernetes docs; the Kubebuilder book; basic AWS when a job posting calls for it
- No certs needed

## 8. Real codebase & interviews — months 14–16
- **Build:** merged bug fix or test improvement in etcd (Go + Raft — direct fit), or Redis / Nginx
- **Milestones:** build and run the project locally → reproduce an open "good first issue" → fix it with a test → get the PR merged
- Interview prep: coding (data structures and algorithms), C, Linux APIs, concurrency, networking, system design; practice explaining your own projects
- ✅ Apply broadly

## Optional later
MIT 6.1810 (xv6), Rust, C++, eBPF, container runtime; platform depth: Helm, service mesh, Backstage
