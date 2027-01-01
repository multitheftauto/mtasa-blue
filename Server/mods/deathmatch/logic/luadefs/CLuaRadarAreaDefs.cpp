/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaRadarAreaDefs.cpp
 *  PURPOSE:     Lua function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaRadarAreaDefs.h"
#include "CDummy.h"
#include <lua/CLuaFunctionParser.h>

void CLuaRadarAreaDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        // Radar area create/destroy funcs
        {"createRadarArea", ArgumentParserWarn<false, CreateRadarArea>},

        // Radar area get funcs
        {"getRadarAreaSize", ArgumentParserWarn<false, GetRadarAreaSize>},
        {"getRadarAreaColor", ArgumentParserWarn<false, GetRadarAreaColor>},
        {"isRadarAreaFlashing", ArgumentParserWarn<false, IsRadarAreaFlashing>},
        {"isInsideRadarArea", ArgumentParserWarn<false, IsInsideRadarArea>},

        // Radar area set funcs
        {"setRadarAreaSize", ArgumentParserWarn<false, SetRadarAreaSize>},
        {"setRadarAreaColor", ArgumentParserWarn<false, SetRadarAreaColor>},
        {"setRadarAreaFlashing", ArgumentParserWarn<false, SetRadarAreaFlashing>},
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
    lua_classfunction(luaVM, "getSize", "getRadarAreaSize", ArgumentParserWarn<false, OOP_GetRadarAreaSize>);
    lua_classfunction(luaVM, "getColor", "getRadarAreaColor");

    lua_classfunction(luaVM, "setSize", "setRadarAreaSize");
    lua_classfunction(luaVM, "setFlashing", "setRadarAreaFlashing");
    lua_classfunction(luaVM, "setColor", "setRadarAreaColor");

    lua_classvariable(luaVM, "flashing", "setRadarAreaFlashing", "isRadarAreaFlashing");
    lua_classvariable(luaVM, "size", "setRadarAreaSize", "getRadarAreaSize", ArgumentParserWarn<false, SetRadarAreaSize>,
                      ArgumentParserWarn<false, OOP_GetRadarAreaSize>);

    lua_registerclass(luaVM, "RadarArea", "Element");
}

std::variant<CRadarArea*, bool> CLuaRadarAreaDefs::CreateRadarArea(lua_State* luaVM, CVector2D position, CVector2D size, std::optional<float> red,
                                                                   std::optional<float> green, std::optional<float> blue, std::optional<float> alpha,
                                                                   std::optional<CElement*> visibleTo)
{
    CResource& resource = lua_getownerresource(luaVM);

    CRadarArea* radarArea = m_pRadarAreaManager->Create(resource.GetDynamicElementRoot());
    if (!radarArea)
        return false;

    SColorRGBA color(red.value_or(255), green.value_or(0), blue.value_or(0), alpha.value_or(255));

    radarArea->SetPosition(CVector(position.fX, position.fY, 0.0f));
    radarArea->SetSize(size);
    radarArea->SetColor(color);

    if (CElement* targetElement = visibleTo.value_or(m_pRootElement))
    {
        radarArea->RemoveVisibleToReference(m_pRootElement);
        radarArea->AddVisibleToReference(targetElement);
    }

    // Tell all the players
    if (resource.IsClientSynced())
        radarArea->Sync(true);

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(radarArea);

    return radarArea;
}

CLuaMultiReturn<float, float> CLuaRadarAreaDefs::GetRadarAreaSize(CRadarArea* radarArea) noexcept
{
    CVector2D size = radarArea->GetSize();
    return CLuaMultiReturn<float, float>{size.fX, size.fY};
}

std::variant<CLuaMultiReturn<float, float>, CVector2D> CLuaRadarAreaDefs::OOP_GetRadarAreaSize(lua_State* luaVM, CRadarArea* radarArea)
{
    CVector2D size = radarArea->GetSize();

    // Keep returning two floats when the caller assigns two results
    if (lua_ncallresult(luaVM) == 2)
        return CLuaMultiReturn<float, float>(size.fX, size.fY);

    return size;
}

CLuaMultiReturn<float, float, float, float> CLuaRadarAreaDefs::GetRadarAreaColor(CRadarArea* radarArea) noexcept
{
    SColor color = radarArea->GetColor();
    return CLuaMultiReturn<float, float, float, float>{color.R, color.G, color.B, color.A};
}

bool CLuaRadarAreaDefs::IsRadarAreaFlashing(CRadarArea* radarArea) noexcept
{
    return radarArea->IsFlashing();
}

bool CLuaRadarAreaDefs::IsInsideRadarArea(CRadarArea* radarArea, CVector2D position)
{
    CVector   areaPosition = radarArea->GetPosition();
    CVector2D areaSize = radarArea->GetSize();

    // Calculate boundaries and make sure they're in ascending order,
    // so it is always safe to start checking from the bottom-left corner
    std::pair<float, float> horizontalBounds = std::minmax(areaPosition.fX, areaPosition.fX + areaSize.fX);
    std::pair<float, float> verticalBounds = std::minmax(areaPosition.fY, areaPosition.fY + areaSize.fY);

    // Do the calc from the bottom-left corner
    return position.fX >= horizontalBounds.first && position.fX <= horizontalBounds.second && position.fY >= verticalBounds.first &&
           position.fY <= verticalBounds.second;
}

bool CLuaRadarAreaDefs::SetRadarAreaSize(CElement* element, CVector2D size)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetRadarAreaSize(*iter, size);
    }

    if (IS_RADAR_AREA(element))
        static_cast<CRadarArea*>(element)->SetSize(size);

    return true;
}

bool CLuaRadarAreaDefs::SetRadarAreaColor(CElement* element, float red, float green, float blue, std::optional<float> alpha)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetRadarAreaColor(*iter, red, green, blue, alpha);
    }

    if (!IS_RADAR_AREA(element))
        return false;

    static_cast<CRadarArea*>(element)->SetColor(SColorRGBA(red, green, blue, alpha.value_or(255)));
    return true;
}

bool CLuaRadarAreaDefs::SetRadarAreaFlashing(CElement* element, bool flashing)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetRadarAreaFlashing(*iter, flashing);
    }

    if (!IS_RADAR_AREA(element))
        return false;

    static_cast<CRadarArea*>(element)->SetFlashing(flashing);
    return true;
}
