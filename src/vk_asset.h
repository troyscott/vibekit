#pragma once

#include "vk_manifest.h"

#include <cstdint>
#include <filesystem>
#include <vector>

namespace vk {

struct Image {
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> rgba;
};

std::filesystem::path resolve_asset_image_path(const AssetManifest& manifest);
Image load_image_rgba(const std::filesystem::path& path);

}  // namespace vk

