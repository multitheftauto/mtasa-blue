/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaSearchLightDefs.h
 *  PURPOSE:     Lua searchlight class functions
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CClientSearchLight;

class CLuaSearchLightDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static CClientSearchLight* CreateSearchLight(lua_State* luaVM, CVector start, CVector end, float startRadius, float endRadius,
                                                 std::optional<bool> renderSpot);

    static CLuaMultiReturn<float, float, float> GetSearchLightStartPosition(CClientSearchLight* searchLight) noexcept;
    static CVector                              OOP_GetSearchLightStartPosition(CClientSearchLight* searchLight) noexcept;
    static CLuaMultiReturn<float, float, float> GetSearchLightEndPosition(CClientSearchLight* searchLight) noexcept;
    static CVector                              OOP_GetSearchLightEndPosition(CClientSearchLight* searchLight) noexcept;
    static float                                GetSearchLightStartRadius(CClientSearchLight* searchLight) noexcept;
    static float                                GetSearchLightEndRadius(CClientSearchLight* searchLight) noexcept;

    static bool SetSearchLightStartPosition(CClientSearchLight* searchLight, CVector position);
    static bool SetSearchLightEndPosition(CClientSearchLight* searchLight, CVector position);
    static bool SetSearchLightStartRadius(CClientSearchLight* searchLight, float radius);
    static bool SetSearchLightEndRadius(CClientSearchLight* searchLight, float radius);

    static CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t> GetSearchLightColor(CClientSearchLight* searchLight);
    static void                                                                    SetSearchLightColor(CClientSearchLight* searchLight, SColor color);
};
