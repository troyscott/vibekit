# Tessera + VibeKit Workflow

Tessera is the asset lab. VibeKit is the runtime and preview surface.

The first shared contract is a small asset manifest that points at a generated
PNG and records the minimum metadata VibeKit needs to preview it. Keep the PNG
and manifest together when possible so relative paths stay portable.

```sh
tessera produces PNG + metadata
vibekit validate asset.toml
vibekit preview asset.toml --out preview.png
```

V1 intentionally does not import Tessera or call Tessera MCP. A later bridge can
ask Tessera for available runs, select an asset, and emit VibeKit manifests.

