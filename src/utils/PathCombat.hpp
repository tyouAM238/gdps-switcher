#pragma once

// Geode 6 dropped std::filesystem: dirs::getSaveDir() now returns an asp::fs::Path.
// The save-folder code here is still written with std::filesystem, so this file
// converts at the edge (through the documented Path::string()) and nothing else changes.

#include <Geode/Geode.hpp>

#include <filesystem>
#include <string>

namespace gdpspath {

    inline std::filesystem::path fromUtf8(std::string const& text) {
        return std::filesystem::path(std::u8string(
            reinterpret_cast<char8_t const*>(text.data()), text.size()
        ));
    }

    inline std::string toUtf8(std::filesystem::path const& path) {
        auto text = path.u8string();
        return std::string(reinterpret_cast<char const*>(text.data()), text.size());
    }

    inline std::filesystem::path saveDir() {
        return fromUtf8(std::string(geode::dirs::getSaveDir().string()));
    }

    inline std::filesystem::path gdpsesDir() {
        return saveDir() / "gdpses";
    }

    // true when child is strictly below parent (both are compared without touching the disk)
    inline bool isInside(std::filesystem::path const& child, std::filesystem::path const& parent) {
        auto relative = child.lexically_normal().lexically_relative(parent.lexically_normal());
        if (relative.empty() || relative == ".") return false;
        return *relative.begin() != "..";
    }

}
