#pragma once

#include <filesystem>
#include <string>

namespace vk {

struct AssetManifest {
    std::string name;
    std::string kind;
    std::filesystem::path image;
    int width = 0;
    int height = 0;
    int frames = 1;
    std::string pivot;
    std::string source;
    std::filesystem::path manifest_path;
};

AssetManifest load_manifest(const std::filesystem::path& path);
void validate_manifest(const AssetManifest& manifest);

}  // namespace vk

