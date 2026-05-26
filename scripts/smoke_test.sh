#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

./build/vibekit doctor
./build/vibekit validate examples/assets/sample_sprite.toml
./build/vibekit preview examples/assets/sample_sprite.toml --out build/preview.png

test -s build/preview.png
echo "smoke ok: build/preview.png"

