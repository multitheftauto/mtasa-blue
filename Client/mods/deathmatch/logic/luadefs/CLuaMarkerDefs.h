/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaMarkerDefs.h
 *  PURPOSE:     Lua marker definitions class header
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"
#include "lua/CLuaMultiReturn.h"

class CClientMarker;

class CLuaMarkerDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static std::variant<CClientMarker*, bool> CreateMarker(lua_State* luaVM, CVector position, std::optional<std::string> type, std::optional<float> size,
                                                           std::optional<std::uint8_t> red, std::optional<std::uint8_t> green, std::optional<std::uint8_t> blue,
                                                           std::optional<std::uint8_t> alpha, std::optional<bool> ignoreAlphaLimits);

    static std::uint32_t                                            GetMarkerCount() noexcept;
    static std::variant<std::string, bool>                          GetMarkerType(CClientMarker* marker);
    static float                                                    GetMarkerSize(CClientMarker* marker) noexcept;
    static CLuaMultiReturn<float, float, float, float>              GetMarkerColor(CClientMarker* marker) noexcept;
    static std::variant<CLuaMultiReturn<float, float, float>, bool> GetMarkerTarget(CClientMarker* marker);
    static std::variant<CVector, bool>                              OOP_GetMarkerTarget(CClientMarker* marker);
    static std::variant<std::string, bool>                          GetMarkerIcon(CClientMarker* marker);

    static bool SetMarkerType(CClientEntity* entity, std::string type);
    static bool SetMarkerSize(CClientEntity* entity, float size);
    static bool SetMarkerColor(CClientEntity* entity, double red, double green, double blue, std::optional<double> alpha);
    static bool SetMarkerTarget(CClientEntity* entity, CVector target);
    static bool SetMarkerIcon(CClientEntity* entity, std::string icon);

    static bool SetCoronaReflectionEnabled(CClientMarker* pMarker, bool bEnabled);
    static bool IsCoronaReflectionEnabled(CClientMarker* pMarker);

    static bool SetMarkerTargetArrowProperties(CClientMarker* marker, std::optional<std::uint8_t> r, std::optional<std::uint8_t> g,
                                               std::optional<std::uint8_t> b, std::optional<std::uint8_t> a, std::optional<float> size);
    static std::variant<CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, float>, bool> GetMarkerTargetArrowProperties(
        CClientMarker* marker) noexcept;
};
