#include "vk_asset.h"
#include "vk_manifest.h"
#include "vk_preview.h"

#include <SDL.h>

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void print_usage() {
    std::cout
        << "VibeKit\n\n"
        << "Usage:\n"
        << "  vibekit doctor\n"
        << "  vibekit validate <asset.toml>\n"
        << "  vibekit preview <asset.toml> --out <preview.png>\n";
}

std::filesystem::path require_path_arg(
    const std::vector<std::string>& args,
    std::size_t index,
    const std::string& label
) {
    if (args.size() <= index || args[index].empty()) {
        throw std::runtime_error("missing " + label);
    }
    return args[index];
}

std::filesystem::path parse_out_path(const std::vector<std::string>& args) {
    for (std::size_t i = 0; i + 1 < args.size(); ++i) {
        if (args[i] == "--out") {
            return args[i + 1];
        }
    }
    throw std::runtime_error("preview requires --out <preview.png>");
}

int run_doctor() {
    SDL_version compiled;
    SDL_VERSION(&compiled);

    std::cout << "VibeKit doctor\n";
    std::cout << "  SDL compiled: " << static_cast<int>(compiled.major) << "."
              << static_cast<int>(compiled.minor) << "." << static_cast<int>(compiled.patch)
              << "\n";
    std::cout << "  SDL linked:   " << SDL_GetRevision() << "\n";
    std::cout << "  status:       ok\n";
    return 0;
}

int run_validate(const std::filesystem::path& manifest_path) {
    const auto manifest = vk::load_manifest(manifest_path);
    const auto image_path = vk::resolve_asset_image_path(manifest);
    if (!std::filesystem::is_regular_file(image_path)) {
        throw std::runtime_error("image file does not exist: " + image_path.string());
    }
    const auto image = vk::load_image_rgba(image_path);
    if (image.width != manifest.width || image.height != manifest.height) {
        throw std::runtime_error("image dimensions do not match manifest");
    }

    std::cout << "valid asset: " << manifest.name << "\n";
    std::cout << "  kind:   " << manifest.kind << "\n";
    std::cout << "  image:  " << image_path << "\n";
    std::cout << "  size:   " << manifest.width << "x" << manifest.height << "\n";
    std::cout << "  source: " << manifest.source << "\n";
    return 0;
}

int run_preview(
    const std::filesystem::path& manifest_path,
    const std::filesystem::path& output_path
) {
    const auto manifest = vk::load_manifest(manifest_path);
    vk::render_preview(manifest, output_path);
    std::cout << "preview written: " << output_path << "\n";
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty() || args[0] == "--help" || args[0] == "-h") {
        print_usage();
        return args.empty() ? 1 : 0;
    }

    try {
        if (args[0] == "doctor") {
            return run_doctor();
        }
        if (args[0] == "validate") {
            return run_validate(require_path_arg(args, 1, "manifest path"));
        }
        if (args[0] == "preview") {
            return run_preview(require_path_arg(args, 1, "manifest path"), parse_out_path(args));
        }

        throw std::runtime_error("unknown command: " + args[0]);
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << "\n";
        return 1;
    }
}

