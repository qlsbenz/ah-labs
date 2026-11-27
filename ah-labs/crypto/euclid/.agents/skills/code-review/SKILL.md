---
name: code-review
description: Review a completed feature against its plan and diff; report ship or rework with severity-tagged findings. Invoke as $code-review after $code-build.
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



# code-review

Invocation: `$code-review <slug>`.

Read `swarm-report/<slug>-plan.md`, `swarm-report/<slug>-build.md`, and the relevant diff. Review acceptance criteria, correctness, security, and test quality. Use a Codex subagent with `.agents/agents/code-reviewer.md` when delegation is available; give it the plan and diff. Otherwise follow that file yourself and disclose that no independent review occurred. This skill is read-only. Report `ship` or `rework`, with findings in `path:line — SEVERITY: problem. fix.` format. A rework verdict supplies input to `$code-build <slug>`.
