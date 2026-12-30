# Target job postings

Bay Area "Software Engineer, Infrastructure" and "Software Engineer, Platform" roles. Review every ~3 months and adjust the roadmap.

Snapshot: 2026-12-01, 19 postings confirmed open on Greenhouse/Ashby APIs or company career sites. Postings close; re-check links before relying on them.

## Postings

### Infrastructure

| # | Company | Title | Level | Languages | Key skills | Base salary |
|---|---|---|---|---|---|---|
| 1 | Google | SWE III, Infrastructure, Cloud Global Networking | Mid (L4), 2 yrs | C++, Python or Go | large-scale infra, distributed systems or networking, performance and debugging | $147K–210K |
| 2 | Databricks | SWE, Infrastructure (IT CorpEng) | Mid, 3+ yrs | Python | Terraform/Pulumi, AWS, Kubernetes (EKS), GitHub Actions, Datadog/Prometheus/Grafana | $136K–187K |
| 3 | LangChain | SWE, Infrastructure | Mid, 3+ yrs | Python | testing (pytest, integration), CI/CD, Kubernetes, release engineering; nice: k6, OpenTelemetry, Helm/Terraform | $175K–250K |
| 4 | Notion | SWE, Web Infrastructure | Early career | JS/TS | browser performance, caching, perf dashboards | $150K–168K |
| 5 | Baseten | SWE, Infrastructure | Entry/mid | Python, Go | Kubernetes, containers, ML model serving, monitoring; GPU nice-to-have | $165K–330K |
| 6 | Sierra | SWE, Infrastructure | 5–7+ yrs | — | cloud, Terraform, CI/CD, Kubernetes, observability, incident response, SSO/RBAC | $230K–390K |
| 7 | OpenAI | SWE, Compute Infrastructure | Not stated | — | distributed systems, OS, networking, Kubernetes scheduling, GPU/HPC, RDMA/NCCL | $230K–405K |
| 8 | Anthropic | Staff+ SWE, Infrastructure (Distributed Systems) | Staff+ | Python, Rust, Go or Java | large-scale distributed systems, Kubernetes, IaC, on-call; nice: eBPF, GPU | $320K–485K |
| 9 | Meta | SWE, Infrastructure | Senior, 8+ yrs | C/C++, Java, Python | large-scale infra, rollouts, monitoring | $184K–257K |
| 10 | Apple | Sr. SWE, Infrastructure Services (Control Plane) | Senior | Go, Java or C++ | multithreading, TCP/IP, BGP, gRPC/Protobuf, consensus; nice: **Kubernetes controllers, etcd/Raft** | $185K–325K |
| 11 | Meta | Network Production Engineer | Senior | Python, Go, C++ | network automation, BGP/OSPF, monitoring, on-call | $154K–217K |

### Platform

| # | Company | Title | Level | Languages | Key skills | Base salary |
|---|---|---|---|---|---|---|
| 12 | Cloudflare | Systems Engineer, Database Platform | Mid | Python, Bash | PostgreSQL HA/failover/DR, Terraform/Ansible, Kubernetes, Prometheus/Grafana | $157K–196K |
| 13 | Cloudflare | Sr. SWE, Kubernetes Platform | Senior | Go, TS, Bash | production Kubernetes on bare metal, Linux debugging, container runtime internals, iptables, incidents; nice: Argo CD, etcd | $194K–266K |
| 14 | Baseten | SWE, Cloud Platform | Mid | Go | **Kubernetes operators (CRDs, reconciliation)**, Terraform, **GitOps (Argo CD/Flux)**, staged rollouts, Linux, networking | $165K–330K |
| 15 | Vercel | SWE, Platform (observability) | Mid/senior | TS + Go/Rust | building metrics/logs/traces systems, high cardinality, object storage | $208K–312K |
| 16 | Figma | SWE, Application Platform | 5+ yrs | Ruby | backend frameworks, async jobs, CI/test infra; idempotency, retries, backpressure | — |
| 17 | Sierra | SWE, Platform | 4+ yrs | — | platform primitives for agents, developer tooling | $230K–390K |
| 18 | Anthropic | Staff+ SWE, Platform | Staff+, 8+ yrs | Python, Go or Rust | service architecture, networking, multi-cloud, Kubernetes | $405K–485K |
| 19 | OpenAI | SWE, Platform Systems | Senior | — | failure detection, tracing/profiling for training jobs, OS, networking, concurrency | $380K–500K |

### Remote: Railway (added 2026-12-09)

Not part of the Bay Area snapshot, so not counted in the patterns below. Railway runs its own cloud on bare metal; both roles are remote (anywhere) and senior. Source: [railway.com/careers](https://railway.com/careers).

| # | Company | Title | Level | Languages | Key skills | Base salary |
|---|---|---|---|---|---|---|
| R1 | Railway | [Senior Infra Engineer: Platform](https://railway.com/careers/infra-platform) | Senior | Go | gRPC, Postgres, **OS primitives (syscalls, cgroups)**, on-call 1–2 weeks/quarter, monitoring/alerts/dashboards, RFCs; go deep in 1–2 of: networking (eBGP/eBPF, WireGuard), orchestration (runtimes, hypervisors), observability (Vector, VictoriaMetrics, ClickHouse), storage (ZFS, Ceph), OCI builds (BuildKit, overlayfs), datacenters | Not stated |
| R2 | Railway | [Senior Infra Engineer: Orchestration](https://railway.com/careers/platform-engineer-orchestration) | Senior | Go or Rust | homegrown orchestrator for clusters, containers and VMs; bin packing; scale to zero; gRPC services; Terraform + Ansible; distributed systems; design docs | Not stated |

- **Take-home (Platform):** "Architect a Container Provisioning Engine to power something like Railway", then a 60-minute session building on it. Stage 6's container exercise and the optional operator are the small version of this.
- **Roadmap fit:** Stage 1 (syscalls), Stages 4–6 (Go, gRPC, Postgres, metrics, Kubernetes, Terraform). Not covered: Ansible, eBPF as a core skill, Rust.
- **Other Railway infra openings (same date):** Networking, Storage, Observability, Compute, Datacenters, Baremetal Orchestration.

### Los Angeles — Revel (added 2026-12-22)

Full-time, on-site in Los Angeles. Excluded from the Bay Area counts below.

| # | Company | Title | Level | Languages | Key skills | Base salary |
|---|---|---|---|---|---|---|
| LA1 | Revel | [Backend Engineer, Rust (Mid-Senior)](https://jobs.ashbyhq.com/revel/80162ebb-d0d8-4466-b873-830d3fbf876f) | Senior, 7+ yrs | Rust or strong C++ with interest in learning Rust | concurrency, networking, real-time messaging, runtime development, latency analysis | Not stated |

Revel builds software that operators use to control industrial hardware. This engineer works on the runtime that executes RevelCode control programs, the messaging system that carries commands and live sensor readings, and the APIs operators use to configure, deploy and monitor equipment.

The team decides what happens when a connection drops and how to recover when repeating a command could have physical consequences. Engineers trace delays and throughput issues across the runtime and services, work with embedded engineers on device drivers, and help frontend and product teams design operator workflows. Some installations run without internet access.

- **Experience.** Revel asks for seven years in backend or systems engineering, including production work with concurrency, networking and message delivery or streaming. Industrial hardware, IoT, real-time systems and offline deployments are pluses. The posting lists ITAR eligibility requirements.
- **Roadmap fit.** Stages 3–5 cover concurrency, network transport and failure recovery. Rust, real-time runtimes and hardware interfaces are natural deep dives after Stage 4.

## Patterns (out of 19)

- **Languages:** Go 11, Python 10, C/C++ 5, TS/JS 5, Rust 3, Java 3
- **Observability:** 15 (Prometheus, Grafana, Datadog, OpenTelemetry); 3 roles are about *building* observability systems
- **Distributed systems / storage / databases:** 15
- **Kubernetes / containers:** 12 (writing operators: 2)
- **Performance and profiling:** 11
- **Networking:** 10
- **Infrastructure as code:** 9 (Terraform 6; GitOps 2)
- **CI/CD and release engineering:** 9
- **AI / GPU infrastructure:** 7
- **On-call and incident response:** 7
- **Security (RBAC, OAuth, mTLS, secrets):** ~6
- **Linux internals:** 5
- **Experience:** median ~5 years where stated; no infra/platform-specific new-grad postings found. Most reachable: Google L4 (2 yrs), Databricks, LangChain (3 yrs), Baseten, Cloudflare Database Platform, Notion.
- **Degree:** "or equivalent experience" almost everywhere; only Baseten strictly requires a BS.

## Infrastructure vs. platform

- **Infrastructure:** closer to the machine: compute, network, storage, GPUs, fleet health, on-call.
- **Platform:** other engineers are the customer: self-serve tools, frameworks, safe rollouts. Language follows the company's stack.
- The labels overlap heavily; pay is similar.

## Gaps vs. the roadmap

Applied to the roadmap on 2026-12-01:
- Go from month 3 (Donovan & Kernighan), main language from Stage 4
- Tests, Prometheus/OpenTelemetry observability and a design doc in every project from Stage 4
- gRPC + Protobuf API for the KV store
- Stage 6: SLOs and alerts, RBAC/secrets/mTLS, PostgreSQL failover drill
- Deep dives: AI/GPU infrastructure, production networking (BGP, iptables)

December 15 revision based on the same snapshot

- Stage 2 introduces Go tests and CI. Stage 4 adds PostgreSQL, Docker, Kubernetes, dashboards and rollback practice.
- Stage 6 centers on self-service deployments and incident response. The custom operator, advanced GitOps, mTLS and PostgreSQL failover are optional.

Still uncovered (low frequency, on-the-job learning): Salt/Ansible, Temporal/workflow engines, Ruby/TS-stack platform roles, hardware-level GPU debugging.
