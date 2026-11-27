---
name: git-flow
description: Guide a Git change from branch through Conventional Commits and PR preparation. Invoke as $git-flow for end-to-end Git workflow.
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



# git-flow

Read `.agents/agents/git-flow.md` and `.agents/rules/git-conventions.md`. Use `$git-conventional-commits` and `$git-pr-description` for their steps when installed. Inspect actual repository state before proposing branch, commit, or PR actions. Require explicit approval before push, tag, merge, or publish. Do not assume release skills exist; handle release decisions from the rule file. Report each completed action and its result.
