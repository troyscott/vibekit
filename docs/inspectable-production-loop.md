# Inspectable Production Loop

VibeKit games are built through inspectable AI production loops.

The practical formula is:

```txt
chat + CLI + artifacts + visual proof + git history
```

This turns AI-assisted game creation from a black-box prompt workflow into a
production system that humans and agents can both inspect, rerun, and improve.

## Core Loop

```txt
vibe -> generate -> extract -> critique -> manifest -> preview -> verify -> commit
```

- **Vibe**: the creator describes intent, style, mechanics, constraints, and
  references in chat.
- **Generate**: Tessera asks model providers such as Krea Pro for candidate
  assets.
- **Extract**: tools convert large or opaque outputs into structured metadata:
  dimensions, frames, palette, source, run id, critic inputs, and manifest
  fields.
- **Critique**: deterministic and AI-assisted critics score the candidate for
  game usefulness.
- **Manifest**: accepted assets get a VibeKit-readable TOML-like contract.
- **Preview**: VibeKit renders an artifact the user and Codex can inspect.
- **Verify**: commands compare the expected contract against the rendered
  result.
- **Commit**: the accepted state lands in Git with the artifacts that justify it.

## Why This Exists

Traditional game tools hide too much state inside editors, scene databases, and
manual review. Agents work better when state is explicit and actions are
commandable.

The loop borrows a key lesson from visual parity harness work: do not ask an
agent to repeatedly infer truth from huge source artifacts when deterministic
tools can extract smaller, comparable representations first.

For games, that means:

```txt
large prompt / image / scene / run output
-> structured inventory
-> focused diff or critique
-> small implementation contract
-> rendered proof
```

## Agent Firewall

The implementation agent should not need every raw upstream artifact in context.
It should work from compact contracts:

- asset manifests
- scene manifests
- critique reports
- preview images
- change summaries
- acceptance criteria

If a command or critic cannot answer a question, escalate back to the review
stage and update the contract. Do not let implementation drift by having the
agent re-interpret giant raw files mid-change.

## VibeKit/Tessera Adaptation

The white-paper pattern:

```txt
extract -> diff -> review -> spec -> implement -> verify
```

maps to Vibe Engineering as:

```txt
generate -> extract metadata -> critique/diff -> manifest -> preview -> verify
```

Tessera owns generation, extraction, criticism, and refinement. VibeKit owns
manifest validation, rendering, preview output, and eventually playable runtime
verification. Codex orchestrates the loop and explains the artifacts to the
creator.

## First-Class Artifacts

Every meaningful step should leave something durable:

- `*.toml` asset and scene manifests
- `*.json` structured inventories, critique reports, and command outputs
- `*.png` previews, contact sheets, and screenshot baselines
- `*.md` written specs and acceptance notes
- Git commits and PRs tying the artifacts together

No parity-essential state should live only in a SaaS dashboard, chat transcript,
or editor session.

## Command Shape

VibeKit commands should grow toward structured, agent-readable output:

```sh
vibekit doctor --json
vibekit validate assets/player_idle.toml --json
vibekit preview assets/player_idle.toml --out build/player_idle.png --json
vibekit inspect build/player_idle.png --json
vibekit compare build/player_idle.png baselines/player_idle.png --json
```

Tessera commands should complement that:

```sh
tessera generate sprite player_idle --out runs/player_idle
tessera critique runs/player_idle --json
tessera export-vibekit runs/player_idle --out assets/player_idle.toml
```

## Acceptance Questions

Before accepting an AI-generated change, the loop should answer:

- What changed?
- Why did it change?
- Which command produced it?
- Which artifact proves it?
- Which critic accepted it?
- Which preview shows it?
- Which commit records it?

If those questions cannot be answered, the work is not inspectable yet.

## Product Principle

The UI, if one is added later, must sit on top of this loop. It should call the
same commands, show the same artifacts, and preserve the same Git-backed
history. The UI is a cockpit for the process, not a hidden source of truth.

