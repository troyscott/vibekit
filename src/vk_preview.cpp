#include "vk_preview.h"

#include "vk_asset.h"

#include <SDL.h>

#include <algorithm>
#include <stdexcept>
#include <string>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wmissing-field-initializers"
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#pragma clang diagnostic pop

namespace vk {
namespace {

class SdlSession {
public:
    SdlSession() {
        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
        }
    }

    ~SdlSession() {
        SDL_Quit();
    }

    SdlSession(const SdlSession&) = delete;
    SdlSession& operator=(const SdlSession&) = delete;
};

}  // namespace

void render_preview(const AssetManifest& manifest, const std::filesystem::path& output_path) {
    const auto image_path = resolve_asset_image_path(manifest);
    const Image image = load_image_rgba(image_path);
    if (image.width != manifest.width || image.height != manifest.height) {
        throw std::runtime_error(
            "image dimensions do not match manifest: " + image_path.string()
        );
    }

    SdlSession sdl;

    const int window_width = std::max(640, image.width + 128);
    const int window_height = std::max(360, image.height + 128);
    SDL_Window* window = SDL_CreateWindow(
        "VibeKit Preview",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        window_width,
        window_height,
        SDL_WINDOW_SHOWN
    );
    if (window == nullptr) {
        throw std::runtime_error(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        SDL_DestroyWindow(window);
        throw std::runtime_error(std::string("SDL_CreateRenderer failed: ") + SDL_GetError());
    }

    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STATIC,
        image.width,
        image.height
    );
    if (texture == nullptr) {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        throw std::runtime_error(std::string("SDL_CreateTexture failed: ") + SDL_GetError());
    }

    SDL_UpdateTexture(texture, nullptr, image.rgba.data(), image.width * 4);
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 34, 37, 43, 255);
    SDL_RenderClear(renderer);

    SDL_Rect target{
        (window_width - image.width) / 2,
        (window_height - image.height) / 2,
        image.width,
        image.height,
    };

    SDL_RenderCopy(renderer, texture, nullptr, &target);
    SDL_RenderPresent(renderer);

    std::vector<unsigned char> pixels(static_cast<std::size_t>(window_width * window_height * 4));
    if (SDL_RenderReadPixels(
            renderer,
            nullptr,
            SDL_PIXELFORMAT_RGBA32,
            pixels.data(),
            window_width * 4
        ) != 0) {
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        throw std::runtime_error(std::string("SDL_RenderReadPixels failed: ") + SDL_GetError());
    }

    std::filesystem::create_directories(output_path.parent_path());
    const int ok = stbi_write_png(
        output_path.string().c_str(),
        window_width,
        window_height,
        4,
        pixels.data(),
        window_width * 4
    );

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    if (ok == 0) {
        throw std::runtime_error("could not write preview PNG: " + output_path.string());
    }
}

}  // namespace vk
