/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaPointLightDefs.cpp
 *  PURPOSE:     Lua point light definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include <lua/CLuaFunctionParser.h>

void CLuaPointLightDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"createLight", ArgumentParserWarn<false, CreateLight>},
        {"getLightType", ArgumentParserWarn<false, GetLightType>},
        {"getLightRadius", ArgumentParserWarn<false, GetLightRadius>},
        {"setLightRadius", ArgumentParserWarn<false, SetLightRadius>},
        {"getLightColor", ArgumentParserWarn<false, GetLightColor>},
        {"setLightColor", ArgumentParserWarn<false, SetLightColor>},
        {"getLightDirection", ArgumentParserWarn<false, GetLightDirection>},
        {"setLightDirection", ArgumentParserWarn<false, SetLightDirection>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaPointLightDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createLight");

    lua_classfunction(luaVM, "getType", "getLightType");
    lua_classfunction(luaVM, "getRadius", "getLightRadius");
    lua_classfunction(luaVM, "getColor", "getLightColor");
    lua_classfunction(luaVM, "getDirection", ArgumentParserWarn<false, OOP_GetLightDirection>);

    lua_classfunction(luaVM, "setRadius", "setLightRadius");
    lua_classfunction(luaVM, "setColor", "setLightColor");
    lua_classfunction(luaVM, "setDirection", "setLightDirection");

    lua_classvariable(luaVM, "type", nullptr, "getLightType");
    lua_classvariable(luaVM, "radius", "setLightRadius", "getLightRadius");
    lua_classvariable(luaVM, "direction", ArgumentParserWarn<false, SetLightDirection>, ArgumentParserWarn<false, OOP_GetLightDirection>);

    lua_registerclass(luaVM, "Light", "Element");
}

CClientPointLights* CLuaPointLightDefs::CreateLight(lua_State* luaVM, int lightType, CVector position, std::optional<float> radius,
                                                    std::optional<std::uint8_t> red, std::optional<std::uint8_t> green, std::optional<std::uint8_t> blue,
                                                    std::optional<CVector> direction, std::optional<bool> createsShadow)
{
    CResource& resource = lua_getownerresource(luaVM);

    SColor color;
    color.R = red.value_or(255);
    color.G = green.value_or(0);
    color.B = blue.value_or(0);

    CVector vecDirection = direction.value_or(CVector());

    CClientPointLights* light = new CClientPointLights(m_pManager, INVALID_ELEMENT_ID);
    light->SetParent(resource.GetResourceDynamicEntity());
    light->SetMode(lightType);
    light->SetPosition(position);
    light->SetRadius(radius.value_or(3.0f));
    light->SetColor(color);
    light->SetDirection(vecDirection);

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(light);

    return light;
}

int CLuaPointLightDefs::GetLightType(CClientPointLights* light) noexcept
{
    return light->GetMode();
}

float CLuaPointLightDefs::GetLightRadius(CClientPointLights* light) noexcept
{
    return light->GetRadius();
}

CLuaMultiReturn<float, float, float> CLuaPointLightDefs::GetLightColor(CClientPointLights* light) noexcept
{
    SColor color = light->GetColor();
    return CLuaMultiReturn<float, float, float>{color.R, color.G, color.B};
}

CLuaMultiReturn<float, float, float> CLuaPointLightDefs::GetLightDirection(CClientPointLights* light) noexcept
{
    CVector direction = light->GetDirection();
    return CLuaMultiReturn<float, float, float>{direction.fX, direction.fY, direction.fZ};
}

std::variant<CLuaMultiReturn<float, float, float>, CVector> CLuaPointLightDefs::OOP_GetLightDirection(lua_State* luaVM, CClientPointLights* light)
{
    CVector direction = light->GetDirection();

    // Keep returning three floats when the caller assigns three results
    if (lua_ncallresult(luaVM) == 3)
        return CLuaMultiReturn<float, float, float>(direction.fX, direction.fY, direction.fZ);

    return direction;
}

bool CLuaPointLightDefs::SetLightRadius(CClientPointLights* light, float radius)
{
    light->SetRadius(radius);
    return true;
}

bool CLuaPointLightDefs::SetLightColor(CClientPointLights* light, float red, float green, float blue)
{
    light->SetColor(SColorRGBA(red, green, blue, 0));
    return true;
}

bool CLuaPointLightDefs::SetLightDirection(CClientPointLights* light, CVector direction)
{
    light->SetDirection(direction);
    return true;
}
