/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaPointLightDefs.cpp
 *  PURPOSE:     Lua browser definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CClientPointLights;

class CLuaPointLightDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static CClientPointLights* CreateLight(lua_State* luaVM, int lightType, CVector position, std::optional<float> radius, std::optional<std::uint8_t> red,
                                           std::optional<std::uint8_t> green, std::optional<std::uint8_t> blue, std::optional<CVector> direction,
                                           std::optional<bool> createsShadow);
    static int                 GetLightType(CClientPointLights* light) noexcept;
    static float               GetLightRadius(CClientPointLights* light) noexcept;
    static CLuaMultiReturn<float, float, float>                        GetLightColor(CClientPointLights* light) noexcept;
    static CLuaMultiReturn<float, float, float>                        GetLightDirection(CClientPointLights* light) noexcept;
    static std::variant<CLuaMultiReturn<float, float, float>, CVector> OOP_GetLightDirection(lua_State* luaVM, CClientPointLights* light);
    static bool                                                        SetLightRadius(CClientPointLights* light, float radius);
    static bool                                                        SetLightColor(CClientPointLights* light, float red, float green, float blue);
    static bool                                                        SetLightDirection(CClientPointLights* light, CVector direction);
};
