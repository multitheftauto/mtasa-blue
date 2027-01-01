/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaPickupDefs.cpp
 *  PURPOSE:     Lua definitions class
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

    static std::variant<CClientPickup*, bool> CreatePickup(lua_State* luaVM, CVector position, std::uint8_t type, double value,
                                                           std::optional<std::uint32_t> respawnInterval, std::optional<double> ammo);

    static auto GetPickupType(CClientPickup* pickup) noexcept;
    static auto GetPickupWeapon(CClientPickup* pickup) noexcept;
    static auto GetPickupAmount(CClientPickup* pickup) noexcept;
    static auto GetPickupAmmo(CClientPickup* pickup) noexcept;

    static bool SetPickupType(CClientEntity* entity, std::uint8_t type, double value, std::optional<double> ammo);
};
