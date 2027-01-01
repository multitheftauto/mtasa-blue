/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaMarkerDefs.h
 *  PURPOSE:     Lua pickup definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"
#include "lua/CLuaMultiReturn.h"

class CMarker;

class CLuaMarkerDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    // Marker create/destroy functions
    static std::variant<CMarker*, bool> CreateMarker(lua_State* luaVM, CVector position, std::optional<std::string> type, std::optional<float> size,
                                                     std::optional<std::uint8_t> red, std::optional<std::uint8_t> green, std::optional<std::uint8_t> blue,
                                                     std::optional<std::uint8_t> alpha, std::optional<std::variant<CElement*, bool>> visibleTo,
                                                     std::optional<bool> ignoreAlphaLimits);

    // Marker get functions
    static std::uint32_t                                            GetMarkerCount() noexcept;
    static std::variant<std::string, bool>                          GetMarkerType(CMarker* marker);
    static float                                                    GetMarkerSize(CMarker* marker) noexcept;
    static CLuaMultiReturn<float, float, float, float>              GetMarkerColor(CMarker* marker) noexcept;
    static std::variant<CLuaMultiReturn<float, float, float>, bool> GetMarkerTarget(CMarker* marker);
    static std::variant<CVector, bool>                              OOP_GetMarkerTarget(CMarker* marker);
    static std::variant<std::string, bool>                          GetMarkerIcon(CMarker* marker);

    // Marker set functions
    static bool SetMarkerType(CElement* element, std::string type);
    static bool SetMarkerSize(CElement* element, float size);
    static bool SetMarkerColor(CElement* element, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha);
    static bool SetMarkerTarget(CElement* element, std::optional<CVector> target);
    static bool SetMarkerIcon(CElement* element, std::string icon);

    static bool SetMarkerTargetArrowProperties(CMarker* marker, std::optional<std::uint8_t> r, std::optional<std::uint8_t> g, std::optional<std::uint8_t> b,
                                               std::optional<std::uint8_t> a, std::optional<float> size);
    static std::variant<CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, float>, bool> GetMarkerTargetArrowProperties(
        CMarker* marker) noexcept;
};
