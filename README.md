# VibeKit

VibeKit is a tiny, command-line-first C++ 2D engine prototype for AI-assisted
game development. V1 focuses on a narrow proof: load a Tessera-style asset
manifest, render it with SDL2, and export a preview PNG without requiring
Xcode.

## Requirements

- macOS with Apple Command Line Tools
- Homebrew SDL2 at `/opt/homebrew/bin/sdl2-config`
- `make`

## Quick Start

```sh
make
./build/vibekit doctor
./build/vibekit validate examples/assets/sample_sprite.toml
./build/vibekit preview examples/assets/sample_sprite.toml --out build/preview.png
```

The preview command opens an SDL2 window briefly, renders the asset centered on
a neutral background, writes the screenshot, and exits.

## Asset Manifest

VibeKit V1 uses a minimal TOML-like manifest under an `[asset]` table:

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

Relative image paths are resolved from the manifest directory. V1 supports
`sprite` and `background` assets.

## Tessera Workflow

Tessera stays separate from VibeKit. The integration point is the manifest
contract:

```sh
tessera produces PNG + metadata
vibekit validate asset.toml
vibekit preview asset.toml --out preview.png
```

That keeps Tessera focused on generating and critiquing visuals, while VibeKit
focuses on loading, rendering, and eventually running games.

See [docs/architecture.md](docs/architecture.md) for the broader Vibe
Engineering architecture.

## License

MIT
