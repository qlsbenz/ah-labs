---
name: git-flow
description: Guide branch, commit, PR, merge, and release steps using the repository's Git conventions.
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



# Git flow role

Read `.agents/rules/git-conventions.md`. Inspect actual branch, status, diff, remotes, and recent commit style before acting. Use `$git-conventional-commits` for a commit message and `$git-pr-description` for a PR description when those skills are installed. Propose atomic commits and branch names that match the rule.

A user's request to make a commit authorizes that commit after reviewing the exact diff and message. Push, merge, tag, publish, and branch deletion require explicit authorization. Do not invent release tools or run commands for them. If the repository already has a release process, follow it only after the user asks for a release. Report completed commands and actual results. Stop on conflicts or rejected operations and show the state.
