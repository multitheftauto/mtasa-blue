/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaProjectileDefs.cpp
 *  PURPOSE:     Lua definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CClientProjectile;

class CLuaProjectileDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static std::variant<CClientProjectile*, bool> CreateProjectile(lua_State* luaVM, CClientEntity* creator, std::uint8_t weaponType,
                                                                   std::optional<CVector> origin, std::optional<float> force,
                                                                   std::optional<std::variant<CClientEntity*, bool>> target, std::optional<CVector> rotation,
                                                                   std::optional<CVector> velocity, std::optional<std::uint16_t> model);
    static std::uint8_t                           GetProjectileType(CClientProjectile* projectile) noexcept;
    static std::variant<CClientEntity*, bool>     GetProjectileTarget(CClientProjectile* projectile);
    static CClientEntity*                         GetProjectileCreator(CClientProjectile* projectile) noexcept;
    static float                                  GetProjectileForce(CClientProjectile* projectile) noexcept;
    static std::uint32_t                          GetProjectileCounter(CClientProjectile* projectile) noexcept;
    static bool                                   SetProjectileCounter(CClientProjectile* projectile, std::uint32_t counter);
};
