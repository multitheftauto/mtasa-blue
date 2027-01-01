/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaSearchLightDefs.cpp
 *  PURPOSE:     Lua searchlight class functions
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include <lua/CLuaFunctionParser.h>

void CLuaSearchLightDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"createSearchLight", ArgumentParserWarn<false, CreateSearchLight>},

        {"getSearchLightStartPosition", ArgumentParserWarn<false, GetSearchLightStartPosition>},
        {"getSearchLightEndPosition", ArgumentParserWarn<false, GetSearchLightEndPosition>},
        {"getSearchLightStartRadius", ArgumentParserWarn<false, GetSearchLightStartRadius>},
        {"getSearchLightEndRadius", ArgumentParserWarn<false, GetSearchLightEndRadius>},
        {"getSearchLightColor", ArgumentParser<GetSearchLightColor>},

        {"setSearchLightStartPosition", ArgumentParserWarn<false, SetSearchLightStartPosition>},
        {"setSearchLightEndPosition", ArgumentParserWarn<false, SetSearchLightEndPosition>},
        {"setSearchLightStartRadius", ArgumentParserWarn<false, SetSearchLightStartRadius>},
        {"setSearchLightEndRadius", ArgumentParserWarn<false, SetSearchLightEndRadius>},
        {"setSearchLightColor", ArgumentParser<SetSearchLightColor>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaSearchLightDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createSearchLight");
    lua_classfunction(luaVM, "getStartPosition", ArgumentParserWarn<false, OOP_GetSearchLightStartPosition>);
    lua_classfunction(luaVM, "getEndPosition", ArgumentParserWarn<false, OOP_GetSearchLightEndPosition>);
    lua_classfunction(luaVM, "getStartRadius", "getSearchLightStartRadius");
    lua_classfunction(luaVM, "getEndRadius", "getSearchLightEndRadius");
    lua_classfunction(luaVM, "setStartPosition", "setSearchLightStartPosition");
    lua_classfunction(luaVM, "setEndPosition", "setSearchLightEndPosition");
    lua_classfunction(luaVM, "setStartRadius", "setSearchLightStartRadius");
    lua_classfunction(luaVM, "setEndRadius", "setSearchLightEndRadius");

    lua_classvariable(luaVM, "startPosition", ArgumentParserWarn<false, SetSearchLightStartPosition>,
                      ArgumentParserWarn<false, OOP_GetSearchLightStartPosition>);
    lua_classvariable(luaVM, "endPosition", ArgumentParserWarn<false, SetSearchLightEndPosition>, ArgumentParserWarn<false, OOP_GetSearchLightEndPosition>);
    lua_classvariable(luaVM, "startRadius", "setSearchLightStartRadius", "getSearchLightStartRadius");
    lua_classvariable(luaVM, "endRadius", "setSearchLightEndRadius", "getSearchLightEndRadius");

    lua_registerclass(luaVM, "SearchLight", "Element");
}

CClientSearchLight* CLuaSearchLightDefs::CreateSearchLight(lua_State* luaVM, CVector start, CVector end, float startRadius, float endRadius,
                                                           std::optional<bool> renderSpot)
{
    CResource& resource = lua_getownerresource(luaVM);

    CClientSearchLight* light = new CClientSearchLight(m_pManager, INVALID_ELEMENT_ID);
    light->SetParent(resource.GetResourceDynamicEntity());
    light->SetStartPosition(start);
    light->SetEndPosition(end);
    light->SetStartRadius(startRadius);
    light->SetEndRadius(endRadius);
    light->SetRenderSpot(renderSpot.value_or(true));

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(light);

    return light;
}

CLuaMultiReturn<float, float, float> CLuaSearchLightDefs::GetSearchLightStartPosition(CClientSearchLight* searchLight) noexcept
{
    const CVector& position = searchLight->GetStartPosition();
    return CLuaMultiReturn<float, float, float>{position.fX, position.fY, position.fZ};
}

CVector CLuaSearchLightDefs::OOP_GetSearchLightStartPosition(CClientSearchLight* searchLight) noexcept
{
    return searchLight->GetStartPosition();
}

CLuaMultiReturn<float, float, float> CLuaSearchLightDefs::GetSearchLightEndPosition(CClientSearchLight* searchLight) noexcept
{
    const CVector& position = searchLight->GetEndPosition();
    return CLuaMultiReturn<float, float, float>{position.fX, position.fY, position.fZ};
}

CVector CLuaSearchLightDefs::OOP_GetSearchLightEndPosition(CClientSearchLight* searchLight) noexcept
{
    return searchLight->GetEndPosition();
}

float CLuaSearchLightDefs::GetSearchLightStartRadius(CClientSearchLight* searchLight) noexcept
{
    return searchLight->GetStartRadius();
}

float CLuaSearchLightDefs::GetSearchLightEndRadius(CClientSearchLight* searchLight) noexcept
{
    return searchLight->GetEndRadius();
}

bool CLuaSearchLightDefs::SetSearchLightStartPosition(CClientSearchLight* searchLight, CVector position)
{
    searchLight->SetStartPosition(position);
    return true;
}

bool CLuaSearchLightDefs::SetSearchLightEndPosition(CClientSearchLight* searchLight, CVector position)
{
    searchLight->SetEndPosition(position);
    return true;
}

bool CLuaSearchLightDefs::SetSearchLightStartRadius(CClientSearchLight* searchLight, float radius)
{
    searchLight->SetStartRadius(radius);
    return true;
}

bool CLuaSearchLightDefs::SetSearchLightEndRadius(CClientSearchLight* searchLight, float radius)
{
    searchLight->SetEndRadius(radius);
    return true;
}

CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t> CLuaSearchLightDefs::GetSearchLightColor(CClientSearchLight* searchLight)
{
    SColor color = searchLight->GetColor();
    return CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t>{color.R, color.G, color.B, color.A};
}

void CLuaSearchLightDefs::SetSearchLightColor(CClientSearchLight* searchLight, SColor color)
{
    searchLight->SetColor(color);
}
