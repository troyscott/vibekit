#include "vk_asset.h"

#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace vk {

std::filesystem::path resolve_asset_image_path(const AssetManifest& manifest) {
    if (manifest.image.is_absolute()) {
        return manifest.image;
    }
    return manifest.manifest_path.parent_path() / manifest.image;
}

Image load_image_rgba(const std::filesystem::path& path) {
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* data = stbi_load(path.string().c_str(), &width, &height, &channels, 4);
    if (data == nullptr) {
        throw std::runtime_error("could not load image: " + path.string());
    }

    Image image;
    image.width = width;
    image.height = height;
    image.rgba.assign(data, data + (width * height * 4));
    stbi_image_free(data);
    return image;
}

}  // namespace vk

