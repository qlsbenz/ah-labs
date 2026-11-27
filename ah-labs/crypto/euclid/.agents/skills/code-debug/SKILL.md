---
name: code-debug
description: Reproduce and diagnose a failing test or bug, apply a minimal evidence-based fix, and rerun the reproduction. Invoke as $code-debug.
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



# code-debug

Invocation: `$code-debug "<symptom or failing test>"`; optionally include a feature slug.

Read `.agents/agents/code-debugger.md` and the relevant `swarm-report/` report. Use a Codex subagent when delegation is available; otherwise follow the debugger instructions yourself and disclose that no independent debugger was used. Reproduce before changing code. Test hypotheses with concrete probes, apply the smallest supported fix, rerun the same reproduction, then run relevant regression tests. Report exact commands and results. If reproduction fails, request the missing steps instead of guessing.
