#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>

using namespace geode::prelude;

class $modify(GSGManager, GManager) {

    struct Fields {
        static std::vector<GSGManager*> m_managers;
        std::string m_originalFileName;
    };

    void setup() override;
#ifndef GEODE_IS_IOS
    // The iOS bindings for 2.2091 have no address for GManager::save, so it cannot be hooked there.
    bool save(bool async);
#endif
    static void updateFileNames();
};
