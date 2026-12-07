#include "GManager.hpp"
#include "../utils/GDPSMain.hpp"
#include "../utils/PathCompat.hpp"

#ifdef GEODE_IS_IOS
    static constexpr const char* const gdpsesPath = "save/gdpses";
#else
    static constexpr const char* const gdpsesPath = "gdpses";
#endif

std::vector<GSGManager*> GSGManager::Fields::m_managers = {};

// Makes sure the save folder of the selected server exists. Returns an error text on failure.
static std::string ensureServerDir(std::string const& saveDir) {
    const auto dir = gdpspath::gdpsesDir() / saveDir;

    std::error_code err;
    if (std::filesystem::exists(dir, err)) return "";
    if (err) {
        return fmt::format("Failed to check if directory exists: {}", err.message());
    }

    std::filesystem::create_directories(dir, err);
    if (err) {
        return fmt::format("Failed to setup save file: {}", err.message());
    }
    return "";
}

void GSGManager::setup() {
    if (getUserObject("DONT_CHANGE_DIR"_spr)) return GManager::setup();
    const auto main = GDPSMain::get();
    if (!main->isActive()) return GManager::setup();
    if (m_fields->m_originalFileName != "") return GManager::setup();
    
    m_fields->m_originalFileName = m_fileName;
    GSGManager::Fields::m_managers.push_back(this);

    auto server = main->m_servers[main->m_currentServer];

    auto error = ensureServerDir(server->saveDir);
    if (!error.empty()) {
        main->registerIssue(error);
        return log::error(
            "Failed to prepare directory '{}', data will not save: {}",
            gdpspath::toUtf8(gdpspath::gdpsesDir() / server->saveDir), error
        );
    }

    m_fileName = fmt::format("{}/{}/{}", gdpsesPath, server->saveDir, m_fileName);
    GManager::setup();
}

#ifndef GEODE_IS_IOS
// GD 2.2091 changed this from `void save()` to `bool save(bool async)`
bool GSGManager::save(bool async) {
    if (GDPSMain::get()->shouldSaveGameData()) return GManager::save(async);
    return false;
}
#endif

void GSGManager::updateFileNames() {
    log::debug("Updating filenames");
    for (auto manager : Fields::m_managers) {
        if (!manager) continue;
        const auto main = GDPSMain::get();
        auto res = main->getCurrentServer();
        if (!res) {
            log::error("{}", res.unwrapErr());
            continue;
        }
        auto server = res.unwrap();

        auto error = ensureServerDir(server->saveDir);
        if (!error.empty()) {
            main->registerIssue(error);
            log::error(
                "Failed to prepare directory '{}', data will not save: {}",
                gdpspath::toUtf8(gdpspath::gdpsesDir() / server->saveDir), error
            );
            continue;
        }

        if (main->isActive()) {
            manager->m_fileName = fmt::format("{}/{}/{}", gdpsesPath, server->saveDir, manager->m_fields->m_originalFileName);
        }
    }
}
