/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaWeaponDefs.cpp
 *  PURPOSE:     Lua definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"
#include "lua/CLuaFunctionParser.h"

class CLuaWeaponDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static std::variant<std::string, bool>    GetWeaponNameFromID(std::uint8_t weaponID);
    static std::variant<std::uint8_t, bool>   GetWeaponIDFromName(std::string name);
    static std::variant<int, bool>            GetSlotFromWeapon(std::variant<int, std::string> weaponType);
    static std::variant<CClientWeapon*, bool> CreateWeapon(lua_State* luaVM, std::variant<int, std::string> weaponType, CVector position);
    static bool                               SetWeaponProperty(CClientWeapon* weapon, WeaponProperty::Enum weaponProperty, std::variant<CVector, float> value);
    static std::variant<float, int, bool, CLuaMultiReturn<float, float, float>> GetWeaponProperty(lua_State*                                     luaVM,
                                                                                                  std::variant<CClientWeapon*, int, std::string> weapon,
                                                                                                  std::variant<int, std::string>                 weaponSkill,
                                                                                                  WeaponProperty::Enum                           property);
    static std::variant<float, int, bool, CLuaMultiReturn<float, float, float>> GetOriginalWeaponProperty(lua_State*                     luaVM,
                                                                                                          std::variant<int, std::string> weapon,
                                                                                                          std::variant<int, std::string> weaponSkill,
                                                                                                          WeaponProperty::Enum           property);
    static bool                                                                 FireWeapon(CClientWeapon* weapon);
    static bool                                                                 SetWeaponState(CClientWeapon* weapon, eWeaponState weaponState);
    static std::string                                                          GetWeaponState(CClientWeapon* weapon);
    static bool SetWeaponTarget(CClientWeapon* weapon, std::variant<CClientEntity*, CVector, CLuaArgument> target, std::optional<std::int32_t> targetBone);
    static std::variant<CLuaMultiReturn<float, float, float>, CClientEntity*> GetWeaponTarget(CClientWeapon* weapon);
    static std::variant<CClientEntity*, bool>                                 GetWeaponOwner(CClientWeapon* weapon);
    static bool                                                               SetWeaponOwner(CClientWeapon* weapon, std::optional<CClientPlayer*> player);
    static bool SetWeaponFlags(CClientWeapon* weapon, eWeaponFlags flag, bool flagValue, std::optional<bool> checkCarTires, std::optional<bool> checkDummies,
                               std::optional<bool> checkObjects, std::optional<bool> checkPeds, std::optional<bool> checkVehicles,
                               std::optional<bool> seeThroughStuff, std::optional<bool> shootThroughStuff);
    static std::variant<bool, CLuaMultiReturn<bool, bool, bool, bool, bool, bool, bool, bool>> GetWeaponFlags(CClientWeapon* weapon, eWeaponFlags flag);
    static bool SetWeaponFiringRate(CClientWeapon* weapon, std::int32_t firingRate);
    static int  GetWeaponFiringRate(CClientWeapon* weapon);
    static bool ResetWeaponFiringRate(CClientWeapon* weapon);
    static int  GetWeaponAmmo(CClientWeapon* weapon);
    static int  GetWeaponClipAmmo(CClientWeapon* weapon);
    static bool SetWeaponAmmo(CClientWeapon* weapon, std::int32_t ammo);
    static bool SetWeaponClipAmmo(CClientWeapon* weapon, std::int32_t clipAmmo);
    static bool SetWeaponRenderEnabled(bool enabled);
    static bool IsWeaponRenderEnabled();
};
