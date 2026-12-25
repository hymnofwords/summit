---
id: SE-07.01
title: "Reproducible builds and dependency management"
level: L2
hard: false
prereqs: ["SE-01.02"]
cues: ["reproducible build", "lockfile", "semantic versioning", "SemVer", "container", "Dockerfile", "supply chain security", "SBOM", "multi-stage build", "build once deploy many"]
---

If building the exact same Git commit on Monday and Thursday produces two different binaries—because a transitive package quietly shipped a minor update—you cannot trust staging tests or reproduce production bugs!

![CI/CD pipeline from Commit, Build, and Test (CI) to Stage, Canary deployment, and Observe (CD), with automatic rollback on SLO breach.](img/overview.svg)

### Pinning dependencies with lockfiles

- A **manifest** (`package.json`, `pyproject.toml`, `Cargo.toml`, `go.mod`) expresses *intent* (compatible ranges like `^2.1.0`).
- A **lockfile** (`package-lock.json`, `uv.lock`, `poetry.lock`, `Cargo.lock`, `go.sum`) records the **exact resolved version AND cryptographic SHA-256 hash** of every direct and transitive package!
- **Always commit the lockfile** for applications (and install in CI with strict frozen mode: `npm ci`, `uv sync --frozen`, `cargo build --locked`).

**Semantic Versioning (SemVer):** `MAJOR.MINOR.PATCH` — bump `MAJOR` for breaking changes, `MINOR` for backward-compatible features, `PATCH` for bugfixes. *(Remember: humans still accidentally break things in minor releases—that's why lockfiles + automated upgrade PRs like Dependabot/Renovate exist!)*

### Build once, promote the exact same artifact

Never run `pip install` or rebuild assets separately on staging and production servers! Build **one immutable artifact** (container image tagged with the **Git commit SHA**, never mutable `:latest`!), verify it in staging, and promote that **exact same digest** straight into production with environment-specific config injected at runtime (*Twelve-Factor App*).

### Clean, fast, minimal container images (multi-stage build)

```text
# Multi-stage build keeps compilers & secrets OUT of the final runtime image
FROM python:3.12-slim AS builder
WORKDIR /app
COPY pyproject.toml uv.lock ./
RUN pip install --no-cache-dir --target=/deps .

FROM python:3.12-slim AS runtime
RUN useradd --create-home appuser
WORKDIR /app
COPY --from=builder /deps /usr/local/lib/python3.12/site-packages
COPY src/ ./src/
USER appuser
CMD ["python", "-m", "src.main"]
```

Notice four essential hygiene habits:
1. Copy dependency manifests **before** source code so Docker's layer cache skips reinstalling packages on ordinary code edits!
2. Drop build tools (`gcc`, dev headers) via **multi-stage builds**—smaller image = faster deploys + smaller attack surface.
3. Run as a **non-root user** (`USER appuser`).
4. **Never bake `.env` or secrets** into image layers or `ARG` (layers stay readable forever in image history!).

### Dependency hygiene & supply-chain safety

Every third-party package you add is **arbitrary code running with your app's permissions**. Audit advisories in CI (`pip-audit`, `npm audit`, `trivy`, `govulncheck`), generate an **SBOM** (Software Bill of Materials) when regulated, and prefer a tiny 15-line helper over pulling a bloated unmaintained package!

> [!pause] Pause and check
> Why is tagging production Docker images with `:latest` dangerous during rollbacks and incident triage?
> <details class="answer">
> <summary>Reveal answer</summary>
> `:latest` is a **mutable pointer**—every push overwrites it. You lose the guarantee that staging and production ran the exact same build, cannot tell which commit is running right now, and cannot cleanly roll back to "the previous image." Tag immutably with the **Git commit SHA** or pin by **image digest (`@sha256:...`)**!
> </details>
