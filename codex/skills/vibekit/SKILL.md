# VibeKit Skill Draft

Use this skill when working on VibeKit projects or Tessera-compatible assets
that need validation or previewing through the VibeKit CLI.

## Commands

Run these from the VibeKit repo root:

```sh
make
./build/vibekit doctor
./build/vibekit validate examples/assets/sample_sprite.toml
./build/vibekit preview examples/assets/sample_sprite.toml --out build/preview.png
```

## Workflow

1. Use `doctor` before debugging build or runtime issues.
2. Use `validate` after creating or editing an asset manifest.
3. Use `preview --out` to produce a PNG Codex can inspect visually.
4. Treat Tessera as a separate asset-generation system. VibeKit consumes PNGs
   and manifest metadata; it does not call Tessera directly in V1.

## Manifest Notes

V1 expects a minimal `[asset]` table with `name`, `kind`, `image`, `width`,
`height`, `frames`, `pivot`, and `source`. Relative images resolve from the
manifest directory.

