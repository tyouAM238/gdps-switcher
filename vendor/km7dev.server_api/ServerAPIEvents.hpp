#pragma once

// std
#include <map>
#include <string>
#include <utility>

// geode
#include <Geode/loader/Mod.hpp>
#if __has_include(<Geode/loader/Event.hpp>)
#include <Geode/loader/Event.hpp>
#endif
#include <Geode/loader/EventExport.hpp> // Geode v6 (was Dispatch.hpp)
#include <Geode/utils/StringMap.hpp>

#ifdef MY_MOD_ID
#undef MY_MOD_ID
#endif

#define MY_MOD_ID "km7dev.server_api"

struct ServerUpdatingEvent : ::geode::Event<ServerUpdatingEvent, bool(const ::geode::Mod*, const ::std::string&)> {
  using Event::Event;
};

// thx prevter for the help

namespace ServerAPIEvents {

/// @brief Represents server information
struct Server {
    /// @brief Handle for server info
    int id;
    /// @brief URL of the server (duh)
    ::std::string url;
    /// @brief ServerAPI will use the server with the highest priority for GD's online features
    int priority;
};

/// @brief Map of int (ID) and pair of string (URL) and int (Priority)
using ServerMap = ::std::map<int, ::std::pair<::std::string, int>>;

// Geode v6 event exports: GEODE_EVENT_EXPORT(return type, name, parameters, arguments to forward).
// They cannot have default arguments, so the convenient overloads are the inline functions below.

/// @brief Gets copy of the server currently in use by ServerAPI
/// @return Server struct representing server currently in use by ServerAPI
GEODE_EVENT_EXPORT(Server, getCurrentServer, (), ());

/// @brief Gets copy of server information from its ID
/// @return Server struct representing the server with the specified ID
GEODE_EVENT_EXPORT(Server, getServerById, (int id), (id));

/// @brief Registers a server for ServerAPI to use
/// @param url The server's URL (e.g. https://www.boomlings.com/)
/// @param priority Its priority with respect to other servers competing for GD to connect to
/// @param sender The mod that registers the server
/// @return Server struct representing the newly registered server
GEODE_EVENT_EXPORT(Server, registerServer, (::std::string url, int priority, ::geode::Mod* sender), (url, priority, sender));

/// @brief Registers a server for ServerAPI to use (the calling mod is the sender)
/// @param url The server's URL (e.g. https://www.boomlings.com/)
/// @param priority Its priority with respect to other servers competing for GD to connect to
/// @return Server struct representing the newly registered server
inline Server registerServer(::std::string url, int priority = 0) {
    return registerServer(::std::move(url), priority, ::geode::Mod::get());
}

/// @brief Updates an existing server
/// @param id Handle to an already existing server
/// @param url The new url for the server to use
/// @param priority The new priority for ServerAPI
/// @param sender The mod that updates the server
GEODE_EVENT_EXPORT(void, updateServer, (int id, ::std::string url, int priority, ::geode::Mod* sender), (id, url, priority, sender));

/// @brief Updates an existing server (the calling mod is the sender)
/// @param id Handle to an already existing server
/// @param url The new url for the server to use
/// @param priority The new priority for ServerAPI
inline void updateServer(int id, ::std::string url, int priority) {
    updateServer(id, ::std::move(url), priority, ::geode::Mod::get());
}

/// @brief Updates an existing server
/// @param server The information to update the server with, the ID being a handle to the already existing server
inline void updateServer(Server server, ::geode::Mod* sender = ::geode::Mod::get()) {
    updateServer(server.id, ::std::move(server.url), server.priority, sender);
}

/// @brief Updates an existing server without updating its priority
/// @param id Handle to an already existing server
/// @param url The new url for the server to use
inline void updateServer(int id, ::std::string url, ::geode::Mod* sender = ::geode::Mod::get()) {
    updateServer(id, ::std::move(url), 0, sender);
}

/// @brief Updates an existing server without updating its URL
/// @param id Handle to an already existing server
/// @param priority The new priority for ServerAPI
inline void updateServer(int id, int priority, ::geode::Mod* sender = ::geode::Mod::get()) {
    updateServer(id, ::std::string(), priority, sender);
}

/// @brief Removes a server from the registry
/// @param id Handle to the server to remove
/// @param sender The mod that removes the server
GEODE_EVENT_EXPORT(void, removeServer, (int id, ::geode::Mod* sender), (id, sender));

/// @brief Removes a server from the registry (the calling mod is the sender)
/// @param id Handle to the server to remove
inline void removeServer(int id) {
    removeServer(id, ::geode::Mod::get());
}

/// @brief Gets the base (https) URL for built-in servers
/// @return Base (https) URL for built-in servers (boomlings.com on vanilla GD)
GEODE_EVENT_EXPORT(::std::string, getBaseUrl, (), ());

/// @brief Gets the secondary (http) URL for built-in servers
/// @return Secondary (http) URL for built-in servers (boomlings.com on vanilla GD)
GEODE_EVENT_EXPORT(::std::string, getSecondaryUrl, (), ());

/// @brief Gets a copy the entire registry of servers
/// @return Map of int (ID) and pair of string (URL) and int (Priority)
GEODE_EVENT_EXPORT(ServerMap, getRegisteredServers, (), ());
} // namespace ServerAPIEvents

namespace ServerAPITrust {
/// @brief Enum representing how trusted a Mod is to clean up after itself.
///
/// ServerAPI switches servers on a dime without warning other mods which
/// may affect crucial systems relying on the server GD is connected to
/// staying the same. While one mod may switch servers while preventing
/// GD from saving player save data to disk, another may not, so this
/// enum represents how trusted a mod is to use ServerAPI safely.
enum class TrustLevel {
    Untrusted = 0, Trusted, HighlyTrusted
};

/// @brief Map of mod IDs to their TrustLevel
using TrustMap = ::geode::utils::StringMap<TrustLevel>;

/// @brief Gets a map of mod IDs to their TrustLevel representing how trusted they are
/// @return Map of mod IDs to their TrustLevel representing how trusted they are
GEODE_EVENT_EXPORT(TrustMap, getTrustedMods, (), ());

/// @brief Gets the TrustLevel associated with a mod using its ID
/// @param modID Mod's ID from its mod.json
/// @return Its trurst level as a TrustLevel enum
inline TrustLevel trustLevelFor(::geode::ZStringView modID) {
    auto trustedMods = getTrustedMods();
    auto it = trustedMods.find(modID);
    if (it == trustedMods.end()) {
        return TrustLevel::Untrusted;
    }
    return it->second;
}

/// @brief Gets the TrustLevel associated with a mod
/// @param mod Pointer to the mod
/// @return Its trurst level as a TrustLevel enum
inline TrustLevel trustLevelFor(::geode::Mod* mod) {
    return trustLevelFor(mod->getID());
}

/// @param modID Mod's ID from its mod.json
/// @return True if the mod is HighlyTrusted
inline bool isHighlyTrusted(::geode::ZStringView modID) {
    auto trustedMods = getTrustedMods();
    auto it = trustedMods.find(modID);
    if (it == trustedMods.end()) {
        return false;
    }
    return it->second == TrustLevel::HighlyTrusted;
}

/// @param mod Pointer to the mod
/// @return True if the mod is HighlyTrusted
inline bool isHighlyTrusted(::geode::Mod* mod) {
    return isHighlyTrusted(mod->getID());
}

/// @param modID Mod's ID from its mod.json
/// @return True if the mod is Trusted or HighlyTrusted
inline bool isTrusted(::geode::ZStringView modID) {
    auto trustedMods = getTrustedMods();
    auto it = trustedMods.find(modID);
    if (it == trustedMods.end()) {
        return false;
    }
    return it->second >= TrustLevel::Trusted;
}

/// @param mod Pointer to the mod
/// @return True if the mod is Trusted or HighlyTrusted
inline bool isTrusted(::geode::Mod* mod) {
    return isTrusted(mod->getID());
}
} // namespace ServerAPITrust

#undef MY_MOD_ID
