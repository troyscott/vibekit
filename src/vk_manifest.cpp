#include "vk_manifest.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <unordered_map>

namespace vk {
namespace {

std::string trim(std::string value) {
    auto first = std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
    auto last = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    }).base();
    if (first >= last) {
        return {};
    }
    return std::string(first, last);
}

std::string strip_quotes(const std::string& value) {
    if (value.size() >= 2 && value.front() == '"' && value.back() == '"') {
        return value.substr(1, value.size() - 2);
    }
    return value;
}

int parse_int(const std::unordered_map<std::string, std::string>& values, const std::string& key) {
    const auto found = values.find(key);
    if (found == values.end()) {
        throw std::runtime_error("missing required manifest key: " + key);
    }
    try {
        return std::stoi(found->second);
    } catch (const std::exception&) {
        throw std::runtime_error("manifest key is not an integer: " + key);
    }
}

std::string parse_string(
    const std::unordered_map<std::string, std::string>& values,
    const std::string& key
) {
    const auto found = values.find(key);
    if (found == values.end()) {
        throw std::runtime_error("missing required manifest key: " + key);
    }
    return strip_quotes(found->second);
}

}  // namespace

AssetManifest load_manifest(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("could not open manifest: " + path.string());
    }

    bool in_asset_table = false;
    std::unordered_map<std::string, std::string> values;
    std::string line;
    int line_number = 0;

    while (std::getline(input, line)) {
        ++line_number;
        const auto comment = line.find('#');
        if (comment != std::string::npos) {
            line = line.substr(0, comment);
        }

        line = trim(line);
        if (line.empty()) {
            continue;
        }
        if (line == "[asset]") {
            in_asset_table = true;
            continue;
        }
        if (!in_asset_table) {
            continue;
        }
        if (line.front() == '[') {
            break;
        }

        const auto equals = line.find('=');
        if (equals == std::string::npos) {
            throw std::runtime_error(
                "invalid manifest line " + std::to_string(line_number) + ": expected key = value"
            );
        }

        values.emplace(trim(line.substr(0, equals)), trim(line.substr(equals + 1)));
    }

    if (!in_asset_table) {
        throw std::runtime_error("manifest does not contain an [asset] table");
    }

    AssetManifest manifest;
    manifest.manifest_path = std::filesystem::absolute(path);
    manifest.name = parse_string(values, "name");
    manifest.kind = parse_string(values, "kind");
    manifest.image = parse_string(values, "image");
    manifest.width = parse_int(values, "width");
    manifest.height = parse_int(values, "height");
    manifest.frames = parse_int(values, "frames");
    manifest.pivot = parse_string(values, "pivot");
    manifest.source = parse_string(values, "source");

    validate_manifest(manifest);
    return manifest;
}

void validate_manifest(const AssetManifest& manifest) {
    if (manifest.name.empty()) {
        throw std::runtime_error("asset name cannot be empty");
    }
    if (manifest.kind != "sprite" && manifest.kind != "background") {
        throw std::runtime_error("asset kind must be 'sprite' or 'background'");
    }
    if (manifest.image.empty()) {
        throw std::runtime_error("asset image cannot be empty");
    }
    if (manifest.width <= 0 || manifest.height <= 0) {
        throw std::runtime_error("asset width and height must be positive");
    }
    if (manifest.frames <= 0) {
        throw std::runtime_error("asset frames must be positive");
    }
    if (manifest.pivot.empty()) {
        throw std::runtime_error("asset pivot cannot be empty");
    }
}

}  // namespace vk

