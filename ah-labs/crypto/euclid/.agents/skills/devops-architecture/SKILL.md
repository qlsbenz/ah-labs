---
name: devops-architecture
description: >
  Consilium role. Reviews infrastructure architecture: platform design, service topology, K8s workload design, inter-service dependencies, IaC structure, scalability, tech debt. Does NOT write code or configs. Invoke as $devops-architecture in Codex.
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



# devops-architecture

Read `.agents/agents/devops-architecture.md` and follow its role, file scope, and output requirements. Use project `AGENTS.md` and relevant repository context. Advisory roles remain read-only. Executing roles make only authorized changes within their scope and run relevant checks. Report actual findings or changes with evidence.
