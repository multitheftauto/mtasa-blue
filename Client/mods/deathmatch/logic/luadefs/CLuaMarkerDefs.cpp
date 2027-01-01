/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaMarkerDefs.cpp
 *  PURPOSE:     Lua marker definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "lua/CLuaFunctionParser.h"

void CLuaMarkerDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"createMarker", ArgumentParserWarn<false, CreateMarker>},

        {"getMarkerCount", ArgumentParserWarn<false, GetMarkerCount>},
        {"getMarkerType", ArgumentParserWarn<false, GetMarkerType>},
        {"getMarkerSize", ArgumentParserWarn<false, GetMarkerSize>},
        {"getMarkerColor", ArgumentParserWarn<false, GetMarkerColor>},
        {"getMarkerTarget", ArgumentParserWarn<false, GetMarkerTarget>},
        {"getMarkerIcon", ArgumentParserWarn<false, GetMarkerIcon>},
        {"getMarkerTargetArrowProperties", ArgumentParser<GetMarkerTargetArrowProperties>},

        {"setMarkerType", ArgumentParserWarn<false, SetMarkerType>},
        {"setMarkerSize", ArgumentParserWarn<false, SetMarkerSize>},
        {"setMarkerColor", ArgumentParserWarn<false, SetMarkerColor>},
        {"setMarkerTarget", ArgumentParserWarn<false, SetMarkerTarget>},
        {"setMarkerIcon", ArgumentParserWarn<false, SetMarkerIcon>},
        {"setMarkerTargetArrowProperties", ArgumentParser<SetMarkerTargetArrowProperties>},

        {"setCoronaReflectionEnabled", ArgumentParser<SetCoronaReflectionEnabled>},
        {"isCoronaReflectionEnabled", ArgumentParser<IsCoronaReflectionEnabled>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaMarkerDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createMarker");
    lua_classfunction(luaVM, "getCount", "getMarkerCount");

    lua_classfunction(luaVM, "getMarkerType", "getMarkerType");
    lua_classfunction(luaVM, "getIcon", "getMarkerIcon");
    lua_classfunction(luaVM, "getSize", "getMarkerSize");
    lua_classfunction(luaVM, "getTarget", ArgumentParserWarn<false, OOP_GetMarkerTarget>);
    lua_classfunction(luaVM, "getColor", "getMarkerColor");
    lua_classfunction(luaVM, "isCoronaReflectionEnabled", "isCoronaReflectionEnabled");

    lua_classfunction(luaVM, "setType", "setMarkerType");
    lua_classfunction(luaVM, "setIcon", "setMarkerIcon");
    lua_classfunction(luaVM, "setSize", "setMarkerSize");
    lua_classfunction(luaVM, "setTarget", "setMarkerTarget");
    lua_classfunction(luaVM, "setColor", "setMarkerColor");
    lua_classfunction(luaVM, "setCoronaReflectionEnabled", "setCoronaReflectionEnabled");

    lua_classvariable(luaVM, "markerType", "setMarkerType", "getMarkerType");
    lua_classvariable(luaVM, "icon", "setMarkerIcon", "getMarkerIcon");
    lua_classvariable(luaVM, "size", "setMarkerSize", "getMarkerSize");

    lua_classvariable(luaVM, "target", ArgumentParserWarn<false, SetMarkerTarget>, ArgumentParserWarn<false, OOP_GetMarkerTarget>);

    lua_registerclass(luaVM, "Marker", "Element");
}

std::variant<CClientMarker*, bool> CLuaMarkerDefs::CreateMarker(lua_State* luaVM, CVector position, std::optional<std::string> type, std::optional<float> size,
                                                                std::optional<std::uint8_t> red, std::optional<std::uint8_t> green,
                                                                std::optional<std::uint8_t> blue, std::optional<std::uint8_t> alpha,
                                                                std::optional<bool> ignoreAlphaLimits)
{
    const std::string markerType = type.value_or("default");
    const auto        ucType = static_cast<unsigned char>(CClientMarker::StringToType(markerType.c_str()));
    if (ucType == CClientMarker::MARKER_INVALID)
        return false;

    CResource& resource = lua_getownerresource(luaVM);

    SColor color = SColorRGBA(red.value_or(0), green.value_or(0), blue.value_or(255), alpha.value_or(255));

    CClientMarker* marker = new CClientMarker(m_pManager, INVALID_ELEMENT_ID, ucType);
    marker->SetParent(resource.GetResourceDynamicEntity());
    marker->SetPosition(position);

    if (ucType == CClientMarker::MARKER_ARROW || ucType == CClientMarker::MARKER_CHECKPOINT)
        marker->SetIgnoreAlphaLimits(ignoreAlphaLimits.value_or(false));

    marker->SetColor(color);
    marker->SetSize(size.value_or(4.0f));

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(marker);

    return marker;
}

std::uint32_t CLuaMarkerDefs::GetMarkerCount() noexcept
{
    return m_pMarkerManager->Count();
}

std::variant<std::string, bool> CLuaMarkerDefs::GetMarkerType(CClientMarker* marker)
{
    SString markerType;
    if (!CClientMarker::TypeToString(marker->GetMarkerType(), markerType))
        return false;

    return std::string(markerType);
}

float CLuaMarkerDefs::GetMarkerSize(CClientMarker* marker) noexcept
{
    return marker->GetSize();
}

CLuaMultiReturn<float, float, float, float> CLuaMarkerDefs::GetMarkerColor(CClientMarker* marker) noexcept
{
    SColor color = marker->GetColor();

    // Check fake alpha for checkpoint and arrow markers when alpha limits are not ignored
    const bool fakeAlpha = !marker->AreAlphaLimitsIgnored() &&
                           (marker->GetMarkerType() == CClientMarker::MARKER_CHECKPOINT || marker->GetMarkerType() == CClientMarker::MARKER_ARROW);

    return CLuaMultiReturn<float, float, float, float>{color.R, color.G, color.B, fakeAlpha ? 255.0f : static_cast<float>(color.A)};
}

std::variant<CLuaMultiReturn<float, float, float>, bool> CLuaMarkerDefs::GetMarkerTarget(CClientMarker* marker)
{
    CClientCheckpoint* checkpoint = marker->GetCheckpoint();
    if (!checkpoint || !checkpoint->HasTarget())
        return false;

    CVector target;
    checkpoint->GetTarget(target);
    return CLuaMultiReturn<float, float, float>{target.fX, target.fY, target.fZ};
}

std::variant<CVector, bool> CLuaMarkerDefs::OOP_GetMarkerTarget(CClientMarker* marker)
{
    CClientCheckpoint* checkpoint = marker->GetCheckpoint();
    if (!checkpoint || !checkpoint->HasTarget())
        return false;

    CVector target;
    checkpoint->GetTarget(target);
    return target;
}

std::variant<std::string, bool> CLuaMarkerDefs::GetMarkerIcon(CClientMarker* marker)
{
    CClientCheckpoint* checkpoint = marker->GetCheckpoint();
    if (!checkpoint)
        return false;

    SString markerIcon;
    CClientCheckpoint::IconToString(static_cast<unsigned char>(checkpoint->GetIcon()), markerIcon);
    return std::string(markerIcon);
}

bool CLuaMarkerDefs::SetMarkerType(CClientEntity* entity, std::string type)
{
    if (entity->CountChildren() && entity->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = entity->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerType(*iter, type);
    }

    const auto ucType = static_cast<unsigned char>(CClientMarker::StringToType(type.c_str()));
    if (ucType == CClientMarker::MARKER_INVALID)
        return false;

    if (IS_MARKER(entity))
        static_cast<CClientMarker*>(entity)->SetMarkerType(static_cast<CClientMarker::eMarkerType>(ucType));

    return true;
}

bool CLuaMarkerDefs::SetMarkerSize(CClientEntity* entity, float size)
{
    if (entity->CountChildren() && entity->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = entity->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerSize(*iter, size);
    }

    if (!IS_MARKER(entity))
        return false;

    static_cast<CClientMarker*>(entity)->SetSize(size);
    return true;
}

bool CLuaMarkerDefs::SetMarkerColor(CClientEntity* entity, double red, double green, double blue, std::optional<double> alpha)
{
    if (entity->CountChildren() && entity->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = entity->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerColor(*iter, red, green, blue, alpha);
    }

    if (!IS_MARKER(entity))
        return false;

    const double alphaValue = alpha.value_or(255.0);
    if (red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255 || alphaValue < 0 || alphaValue > 255)
        return false;

    SColor color;
    color.R = static_cast<unsigned char>(red);
    color.G = static_cast<unsigned char>(green);
    color.B = static_cast<unsigned char>(blue);
    color.A = static_cast<unsigned char>(alphaValue);

    static_cast<CClientMarker*>(entity)->SetColor(color);
    return true;
}

bool CLuaMarkerDefs::SetMarkerTarget(CClientEntity* entity, CVector target)
{
    if (entity->CountChildren() && entity->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = entity->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerTarget(*iter, target);
    }

    if (!IS_MARKER(entity))
        return false;

    CClientCheckpoint* checkpoint = static_cast<CClientMarker*>(entity)->GetCheckpoint();
    if (!checkpoint)
        return false;

    checkpoint->SetNextPosition(target);
    checkpoint->SetIcon(CClientCheckpoint::ICON_ARROW);
    checkpoint->SetHasTarget(true);
    checkpoint->SetTarget(target);

    return true;
}

bool CLuaMarkerDefs::SetMarkerIcon(CClientEntity* entity, std::string icon)
{
    if (entity->CountChildren() && entity->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = entity->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerIcon(*iter, icon);
    }

    const unsigned char ucIcon = CClientCheckpoint::StringToIcon(icon.c_str());
    if (ucIcon == CClientCheckpoint::ICON_INVALID)
        return false;

    if (!IS_MARKER(entity))
        return false;

    CClientCheckpoint* checkpoint = static_cast<CClientMarker*>(entity)->GetCheckpoint();
    if (!checkpoint)
        return false;

    checkpoint->SetIcon(static_cast<unsigned int>(ucIcon));
    return true;
}

bool CLuaMarkerDefs::SetCoronaReflectionEnabled(CClientMarker* pMarker, bool bEnabled)
{
    CClientCorona* pCorona = pMarker->GetCorona();
    if (!pCorona)
        return false;

    pCorona->SetReflectionEnabled(bEnabled);
    return true;
}

bool CLuaMarkerDefs::IsCoronaReflectionEnabled(CClientMarker* pMarker)
{
    CClientCorona* pCorona = pMarker->GetCorona();
    if (!pCorona)
        return false;

    return pCorona->IsReflectionEnabled();
}

static bool ApplyMarkerTargetArrowProperties(CClientEntity* entity, const SColor& color, float size)
{
    if (entity->CountChildren() && entity->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = entity->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                ApplyMarkerTargetArrowProperties(*iter, color, size);
    }

    if (!IS_MARKER(entity))
        return false;

    CClientCheckpoint* checkpoint = static_cast<CClientMarker*>(entity)->GetCheckpoint();
    if (!checkpoint || checkpoint->GetIcon() != CClientCheckpoint::ICON_ARROW)
        return false;

    checkpoint->SetTargetArrowProperties(color, size);
    return true;
}

bool CLuaMarkerDefs::SetMarkerTargetArrowProperties(CClientMarker* marker, std::optional<std::uint8_t> r, std::optional<std::uint8_t> g,
                                                    std::optional<std::uint8_t> b, std::optional<std::uint8_t> a, std::optional<float> size)
{
    SColor color;
    color.R = r.value_or(255);
    color.G = g.value_or(64);
    color.B = b.value_or(64);
    color.A = a.value_or(255);

    return ApplyMarkerTargetArrowProperties(marker, color, size.value_or(marker->GetSize() * 0.625f));
}

std::variant<CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, float>, bool> CLuaMarkerDefs::GetMarkerTargetArrowProperties(
    CClientMarker* marker) noexcept
{
    CClientCheckpoint* checkpoint = marker->GetCheckpoint();
    if (!checkpoint)
        return false;

    if (!checkpoint->HasTarget() || marker->GetMarkerType() != CClientMarker::MARKER_CHECKPOINT)
        return false;

    SColor color = checkpoint->GetTargetArrowColor();
    return CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, float>(color.R, color.G, color.B, color.A, checkpoint->GetTargetArrowSize());
}
