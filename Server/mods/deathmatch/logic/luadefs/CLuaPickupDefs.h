/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaPickupDefs.h
 *  PURPOSE:     Lua pickup definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CLuaPickupDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    // Create/destroy
    static std::variant<CPickup*, bool> CreatePickup(lua_State* luaVM, CVector position, std::uint8_t type, double value,
                                                     std::optional<std::uint32_t> respawnInterval, std::optional<double> ammo);

    // Get
    static auto GetPickupType(CPickup* pickup) noexcept;
    static auto GetPickupWeapon(CPickup* pickup) noexcept;
    static auto GetPickupAmount(CPickup* pickup) noexcept;
    static auto GetPickupAmmo(CPickup* pickup) noexcept;
    static auto GetPickupRespawnInterval(CPickup* pickup) noexcept;
    static auto IsPickupSpawned(CPickup* pickup) noexcept;

    // Set
    static bool SetPickupType(CElement* element, std::uint8_t type, double value, std::optional<double> ammo);
    static bool SetPickupRespawnInterval(CElement* element, std::uint32_t interval);
    static bool UsePickup(CElement* element, CPlayer* player);
};
