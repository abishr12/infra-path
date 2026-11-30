# Infra Software Engineer Roadmap

C-first systems foundations → distributed systems → production & platform. ~15–16 months at ~10 hrs/week. Advance on proficiency, not the calendar: move on only when you can build, explain, test, and debug the stage's project.

## 1. Linux systems programming — months 1–2
- Practical first: build, then read just in time for each feature
- *The Linux Programming Interface* (Kerrisk) and CS:APP ch. 8 as references; Linux System Programming (Udemy, Mohan M) optional — check reviews first
- **Build:** Unix shell: job control via CS:APP Shell Lab (tshlab) and its trace tests, then extend it with redirection and pipes

## 2. C & computer systems — months 3–4
- CMU 15-213 lectures + CS:APP ch. 3, 7, parts of 9; ch. 2 revisited as needed (first pass done)
- Labs: Bomb Lab, Malloc Lab (Data Lab and Attack Lab optional)
- **Build:** working memory allocator
- May run to ~3 months at 10 hrs/week (Malloc Lab is big); advance on proficiency

## 3. Concurrency & OS — months 5–6
- OSTEP: virtual memory + concurrency sections
- **Build:** thread pool with bounded queue
- ✅ Checkpoint: review target job postings; note language demand (Go / C++ / Rust)
- Start coding-interview practice: 1–2 problems/week from here on
- Start Go on the side: Tour of Go, *Learn Go with Tests*

## 4. Network programming — months 7–8
- Beej's Guide to Network Programming, then TLPI on epoll
- **Build:** concurrent TCP server → HTTP server, in C and again in Go
- Optional: CS:APP Proxy Lab (concurrent caching web proxy)
- ✅ Start selective applications (backend / infra-leaning roles)

## 5. Distributed systems — months 9–11
- Go should already be comfortable from Stages 3–4 (6.5840 labs are in Go)
- *Designing Data-Intensive Applications* (Kleppmann), alongside the labs
- MIT 6.5840 labs: MapReduce → Raft → fault-tolerant KV store
- **Build:** Raft-backed KV store passing the lab tests

## 6. Performance — month 12
- *Systems Performance* (Gregg): methodology, CPU, memory chapters
- Tools: perf, strace, gdb, flame graphs, sanitizers
- **Build:** benchmark the HTTP server or KV store, fix a bottleneck, write up before/after

## 7. Production & platform — months 12–14
- *Kubernetes Up & Running*; basic AWS
- Container internals: Linux namespaces, cgroups, overlay filesystems
- Networking for infra: DNS, load balancing, TLS basics
- Observability: Prometheus metrics, logs, tracing basics
- Infrastructure as code: Terraform (warm-up: recreate the `csapp` VM; then the cluster and its networking)
- CI/CD: GitHub Actions that test the KV store, build an image, and push it to a registry
- GitOps: deploy with Argo CD, so git is the source of truth for the cluster
- **Build:** a Kubernetes operator for the KV store (Go + kubebuilder): a `KVCluster` resource that creates pods, forms the Raft cluster, and replaces failed members; deployed via the pipeline above, with metrics
- No certs needed

## 8. Real codebase & interviews — months 14–16
- Contribute to etcd (Go + Raft — direct fit), or Redis / Nginx
- **Build:** merged bug fix or test improvement
- Interview prep: coding (data structures and algorithms), C, Linux APIs, concurrency, networking, system design
- ✅ Apply broadly

## Optional later
MIT 6.1810 (xv6), Rust, C++, eBPF, container runtime; platform depth: Helm, service mesh, Backstage
