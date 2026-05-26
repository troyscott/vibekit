# Vibe Engineering Architecture

VibeKit is the runtime layer of a broader Vibe Engineering workflow. The goal is
not to build another traditional editor. The goal is to make game creation
commandable, inspectable, repeatable, and friendly to AI agents.

The operating doctrine is captured in
[Inspectable Production Loop](inspectable-production-loop.md).

## System Map

```mermaid
flowchart LR
    creator["Creator intent\nvibe, rules, references"]
    codex["Codex\nAI IDE and operator"]
    tessera["Tessera\nasset generation loop"]
    krea["Krea Pro\nimage/video model provider"]
    assets["PNG assets\nmetadata\nrun logs"]
    manifests["VibeKit asset manifests\nTOML-like contract"]
    vibekit["VibeKit\nC++ runtime and CLI"]
    preview["Preview PNG\nSDL window\nfuture playable scene"]
    git["GitHub\nversioned project state"]

    creator --> codex
    codex --> tessera
    tessera --> krea
    krea --> tessera
    tessera --> assets
    assets --> manifests
    codex --> manifests
    manifests --> vibekit
    vibekit --> preview
    preview --> codex
    codex --> git
    vibekit --> git
```

## Responsibilities

- **Codex** is the AI IDE. It edits files, runs commands, reads structured
  output, inspects previews, and commits improved project state.
- **Tessera** is the asset lab. It turns prompts, references, and style goals
  into generated assets using a Generator -> Critic -> Refiner loop.
- **Krea Pro** is a model provider used by Tessera, not by VibeKit directly.
- **VibeKit** is the truth layer. It validates manifests, loads assets, renders
  previews, and grows toward playable scenes and export targets.
- **GitHub** stores the open project history so humans and agents can review,
  branch, revert, and collaborate.

## Vibe Loop

```mermaid
sequenceDiagram
    participant Human as Creator
    participant Codex as Codex
    participant Tessera as Tessera
    participant Krea as Krea Pro
    participant VibeKit as VibeKit
    participant Git as GitHub

    Human->>Codex: Describe the game vibe
    Codex->>Tessera: Request asset candidates
    Tessera->>Krea: Generate visual asset
    Krea-->>Tessera: Return image
    Tessera->>Tessera: Critique and refine
    Tessera-->>Codex: PNG, metadata, run log
    Codex->>VibeKit: Write/validate asset manifest
    VibeKit-->>Codex: Structured validation result
    Codex->>VibeKit: Render preview PNG
    VibeKit-->>Codex: Screenshot/preview
    Codex-->>Human: Show result and summarize tradeoffs
    Codex->>Git: Commit accepted state
```

## Current How-To

V1 uses a manifest-only bridge. Tessera and Krea remain outside the VibeKit
runtime.

```sh
# 1. Build the VibeKit CLI.
make

# 2. Check the local toolchain/runtime.
./build/vibekit doctor

# 3. Validate a Tessera-compatible asset manifest.
./build/vibekit validate examples/assets/sample_sprite.toml

# 4. Render an inspectable preview.
./build/vibekit preview examples/assets/sample_sprite.toml --out build/preview.png
```

The manifest is the first shared contract:

```toml
[asset]
name = "sample_sprite"
kind = "sprite"
image = "sample_sprite.png"
width = 128
height = 128
frames = 1
pivot = "center"
source = "tessera-compatible"
```

## Next Integration Targets

- Add a Tessera export command that emits VibeKit manifests next to generated
  PNGs.
- Add structured JSON output to `vibekit validate` and `vibekit preview` so
  agents can parse results directly.
- Add scene manifests that reference multiple asset manifests.
- Add screenshot comparison and visual acceptance checks.
- Add Codex skill/plugin commands that chain Tessera generation into VibeKit
  previewing.

