/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *               (Shared logic for modifications)
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaRadarAreaDefs.h
 *  PURPOSE:     Lua radar area definitions class header
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CClientRadarArea;

class CLuaRadarAreaDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static CClientRadarArea* CreateRadarArea(lua_State* luaVM, CVector2D position, CVector2D size, std::optional<float> red, std::optional<float> green,
                                             std::optional<float> blue, std::optional<float> alpha);
    static CLuaMultiReturn<float, float, float, float>            GetRadarAreaColor(CClientRadarArea* radarArea) noexcept;
    static CLuaMultiReturn<float, float>                          GetRadarAreaSize(CClientRadarArea* radarArea) noexcept;
    static std::variant<CLuaMultiReturn<float, float>, CVector2D> OOP_GetRadarAreaSize(lua_State* luaVM, CClientRadarArea* radarArea);
    static bool                                                   IsRadarAreaFlashing(CClientRadarArea* radarArea) noexcept;
    static bool SetRadarAreaColor(CClientRadarArea* radarArea, float red, float green, float blue, std::optional<float> alpha);
    static bool SetRadarAreaFlashing(CClientRadarArea* radarArea, bool flashing);
    static bool SetRadarAreaSize(CClientRadarArea* radarArea, CVector2D size);
    static bool IsInsideRadarArea(CClientRadarArea* radarArea, CVector2D position);
};
