#pragma once

#include "vk_manifest.h"

#include <filesystem>

namespace vk {

void render_preview(const AssetManifest& manifest, const std::filesystem::path& output_path);

}  // namespace vk

