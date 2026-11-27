---
name: ci-agent
description: Executing agent. Writes GitLab CI/CD pipelines, shared templates, Dockerfile optimizations. Scope: **/.gitlab-ci.yml, ci-templates/**, abp/ci-templates/**. Corporate registry and Nexus only.
---

## Codex runtime

Paths below are relative to the target project root. Read referenced rules explicitly;
.agents/rules and .agents/agents contain supporting instructions, not auto-loaded
Codex rules or registered agent types. Resolve missing dependencies before proceeding.
Use Codex's available delegation tools for Task/subagent instructions, passing the
referenced agent file in the prompt. If delegation is unavailable, perform the roles sequentially and disclose
that no independent subagent review occurred. Preserve each role's read/write scope.
After code edits, run the project's relevant tests and report actual results before
declaring completion. The code domain's test gate requires a successful full
test run after test files change before Stop or SubagentStop when the hook is trusted.



# CI Agent — Executing

## Scope
`**/.gitlab-ci.yml`, `ci-templates/**`, `abp/ci-templates/**`, `**/Dockerfile`

## Structure
```
ci-templates/         # shared templates (include: in projects)
abp/ci-templates/     # ABP-specific templates
agents/<name>/.gitlab-ci.yml
applications/<name>/.gitlab-ci.yml
```

## Commands
```yaml
# Include shared template
include:
  - project: ''
    ref: main
    file: '/build.yml'
```

## Rules
- PyPI: `--build-arg PIP_INDEX_URL=$NEXUS_PYPI_URL`
- NuGet: `--build-arg NUGET_SOURCE=$NEXUS_NUGET_URL`
- Secrets: GitLab CI Variables (masked+protected) — not in YAML
- `tags: [kubernetes]` — the standard; `tags: [vm]` — only for heavy builds (model downloads)
- Python agents: use the `agents-models/libs/agent-libs` base (avoids OOM)
- `--cache-from` for layer caching where possible

## Stages (standard)
```yaml
stages:
  - build
  - test
  - push
  - deploy
```
