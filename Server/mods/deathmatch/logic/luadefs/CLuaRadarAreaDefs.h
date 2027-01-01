/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaRadarAreaDefs.h
 *  PURPOSE:     Lua function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CRadarArea;

class CLuaRadarAreaDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    // Radar area create/destroy funcs
    static std::variant<CRadarArea*, bool> CreateRadarArea(lua_State* luaVM, CVector2D position, CVector2D size, std::optional<float> red,
                                                           std::optional<float> green, std::optional<float> blue, std::optional<float> alpha,
                                                           std::optional<CElement*> visibleTo);

    // Radar area get funcs
    static CLuaMultiReturn<float, float>                          GetRadarAreaSize(CRadarArea* radarArea) noexcept;
    static std::variant<CLuaMultiReturn<float, float>, CVector2D> OOP_GetRadarAreaSize(lua_State* luaVM, CRadarArea* radarArea);
    static CLuaMultiReturn<float, float, float, float>            GetRadarAreaColor(CRadarArea* radarArea) noexcept;
    static bool                                                   IsRadarAreaFlashing(CRadarArea* radarArea) noexcept;
    static bool                                                   IsInsideRadarArea(CRadarArea* radarArea, CVector2D position);

    // Radar area set funcs
    static bool SetRadarAreaSize(CElement* element, CVector2D size);
    static bool SetRadarAreaColor(CElement* element, float red, float green, float blue, std::optional<float> alpha);
    static bool SetRadarAreaFlashing(CElement* element, bool flashing);
};
