/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaRadarAreaDefs.cpp
 *  PURPOSE:     Lua radar area definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include <lua/CLuaFunctionParser.h>

void CLuaRadarAreaDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"createRadarArea", ArgumentParserWarn<false, CreateRadarArea>},     {"getRadarAreaColor", ArgumentParserWarn<false, GetRadarAreaColor>},
        {"getRadarAreaSize", ArgumentParserWarn<false, GetRadarAreaSize>},   {"isRadarAreaFlashing", ArgumentParserWarn<false, IsRadarAreaFlashing>},
        {"setRadarAreaColor", ArgumentParserWarn<false, SetRadarAreaColor>}, {"setRadarAreaFlashing", ArgumentParserWarn<false, SetRadarAreaFlashing>},
        {"setRadarAreaSize", ArgumentParserWarn<false, SetRadarAreaSize>},   {"isInsideRadarArea", ArgumentParserWarn<false, IsInsideRadarArea>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaRadarAreaDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createRadarArea");
    lua_classfunction(luaVM, "isInside", "isInsideRadarArea");

    lua_classfunction(luaVM, "isFlashing", "isRadarAreaFlashing");
    lua_classfunction(luaVM, "getSize", ArgumentParserWarn<false, OOP_GetRadarAreaSize>);
    lua_classfunction(luaVM, "getColor", "getRadarAreaColor");

    lua_classfunction(luaVM, "setSize", "setRadarAreaSize");
    lua_classfunction(luaVM, "setFlashing", "setRadarAreaFlashing");
    lua_classfunction(luaVM, "setColor", "setRadarAreaColor");

    lua_classvariable(luaVM, "flashing", "setRadarAreaFlashing", "isRadarAreaFlashing");
    lua_classvariable(luaVM, "size", ArgumentParserWarn<false, SetRadarAreaSize>, ArgumentParserWarn<false, OOP_GetRadarAreaSize>);

    lua_registerclass(luaVM, "RadarArea", "Element");
}

CClientRadarArea* CLuaRadarAreaDefs::CreateRadarArea(lua_State* luaVM, CVector2D position, CVector2D size, std::optional<float> red, std::optional<float> green,
                                                     std::optional<float> blue, std::optional<float> alpha)
{
    CResource& resource = lua_getownerresource(luaVM);

    SColorARGB color(alpha.value_or(255), red.value_or(255), green.value_or(0), blue.value_or(0));

    CClientRadarArea* radarArea = new CClientRadarArea(m_pManager, INVALID_ELEMENT_ID);
    radarArea->SetParent(resource.GetResourceDynamicEntity());
    radarArea->SetPosition(position);
    radarArea->SetSize(size);
    radarArea->SetColor(color);

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(radarArea);

    return radarArea;
}

CLuaMultiReturn<float, float, float, float> CLuaRadarAreaDefs::GetRadarAreaColor(CClientRadarArea* radarArea) noexcept
{
    SColor color = radarArea->GetColor();
    return CLuaMultiReturn<float, float, float, float>{color.R, color.G, color.B, color.A};
}

CLuaMultiReturn<float, float> CLuaRadarAreaDefs::GetRadarAreaSize(CClientRadarArea* radarArea) noexcept
{
    CVector2D size = radarArea->GetSize();
    return CLuaMultiReturn<float, float>{size.fX, size.fY};
}

std::variant<CLuaMultiReturn<float, float>, CVector2D> CLuaRadarAreaDefs::OOP_GetRadarAreaSize(lua_State* luaVM, CClientRadarArea* radarArea)
{
    CVector2D size = radarArea->GetSize();

    // Keep returning two floats when the caller assigns two results
    if (lua_ncallresult(luaVM) == 2)
        return CLuaMultiReturn<float, float>(size.fX, size.fY);

    return size;
}

bool CLuaRadarAreaDefs::IsRadarAreaFlashing(CClientRadarArea* radarArea) noexcept
{
    return radarArea->IsFlashing();
}

bool CLuaRadarAreaDefs::SetRadarAreaColor(CClientRadarArea* radarArea, float red, float green, float blue, std::optional<float> alpha)
{
    radarArea->SetColor(SColorRGBA(red, green, blue, alpha.value_or(255)));
    return true;
}

bool CLuaRadarAreaDefs::SetRadarAreaSize(CClientRadarArea* radarArea, CVector2D size)
{
    radarArea->SetSize(size);
    return true;
}

bool CLuaRadarAreaDefs::SetRadarAreaFlashing(CClientRadarArea* radarArea, bool flashing)
{
    radarArea->SetFlashing(flashing);
    return true;
}

bool CLuaRadarAreaDefs::IsInsideRadarArea(CClientRadarArea* radarArea, CVector2D position)
{
    CVector2D areaPosition = radarArea->GetPosition();
    CVector2D areaSize = radarArea->GetSize();

    // Calculate boundaries and make sure they're in ascending order,
    // so it is always safe to start checking from the bottom-left corner
    std::pair<float, float> horizontalBounds = std::minmax(areaPosition.fX, areaPosition.fX + areaSize.fX);
    std::pair<float, float> verticalBounds = std::minmax(areaPosition.fY, areaPosition.fY + areaSize.fY);

    // Do the calc from the bottom-left corner
    return position.fX >= horizontalBounds.first && position.fX <= horizontalBounds.second && position.fY >= verticalBounds.first &&
           position.fY <= verticalBounds.second;
}
