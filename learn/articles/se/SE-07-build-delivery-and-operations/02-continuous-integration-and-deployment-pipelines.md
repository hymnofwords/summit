---
id: SE-07.02
title: "Continuous integration and deployment pipelines"
level: L3
hard: false
prereqs: ["SE-07.01", "SE-04.01"]
cues: ["CI", "CD", "continuous integration", "continuous delivery", "continuous deployment", "pipeline stages", "artifact promotion", "caching", "DORA metrics"]
---

- **Continuous Integration (CI):** every developer merges small changes into `main` frequently (at least daily), and an automated pipeline compiles, lints, type-checks, and tests every single change in a clean environment.
- **Continuous Delivery (CD):** every green build on `main` produces a verified, deployable artifact ready for **one-click** release.
- **Continuous Deployment:** takes CD one step further—green commits deploy automatically to production with zero human gate!

### Anatomy of a fast, trustworthy CI/CD pipeline

Order stages from **fastest/cheapest checks first** (**fail fast**!) and run independent jobs **in parallel**:

```text
Push / PR
  |-- Stage 1 (~30s, parallel):  formatter check | linter | type-check | secret scan
  |-- Stage 2 (~2-4m, parallel): unit tests | integration tests (DB container) | vuln scan
  |-- Stage 3 (~2m):             build immutable image (tagged with SHA) + SBOM
  |-- Stage 4 (merge to main):   deploy staging -> smoke tests
  |-- Stage 5 (promote digest):  canary prod (5% -> 25% -> 100%) + auto health checks
```

> [!why] Speed is a feature of CI
> When CI finishes in **3–8 minutes**, engineers fix broken tests immediately while context is fresh. When CI takes **50 minutes**, engineers context-switch, batch 12 changes into giant scary PRs, and merge rate collapses! Cache dependency directories and Docker layers, split slow test suites across parallel shards, and keep flaky tests out of the blocking gate ([[SE-04.05]]).

### Secret hygiene & least privilege in CI

- Store credentials exclusively in the CI platform's encrypted secret manager (prefer short-lived **OIDC federation** over static long-lived AWS keys!).
- **Never expose secrets to untrusted fork PRs.**
- Pin third-party CI Actions/plugins to exact **full commit SHAs**, not mutable major tags (`@v3`).
- Mark `main` as **protected**: require passing CI checks + code review before merging.

### Measuring delivery health: the four DORA metrics

Research across thousands of engineering teams (*Accelerate*) found four metrics distinguish elite teams—**and speed and stability reinforce each other** (shipping smaller changes more often *lowers* failure rates!):

| metric | what it measures | elite range |
|---|---|---|
| **Deployment Frequency** | how often code ships to prod | on-demand (multiple/day) |
| **Lead Time for Changes** | commit $\to$ running in prod | < 1 hour (high: < 1 day) |
| **Change Failure Rate** | % of deploys causing outage/rollback | < 5–15% |
| **MTTR (Time to Restore)** | how fast service recovers after failure | < 1 hour |

> [!pause] Pause and check
> Why do smaller, more frequent deployments actually *reduce* Change Failure Rate compared to shipping one giant monthly release?
> <details class="answer">
> <summary>Reveal answer</summary>
> A giant monthly release bundles 200 changes—interactions multiply unpredictably, and when production breaks, finding the culprit among 200 diffs takes hours. A tiny daily release contains 1–3 focused changes: lower blast radius, trivial root-cause isolation, and instant safe rollback!
> </details>
