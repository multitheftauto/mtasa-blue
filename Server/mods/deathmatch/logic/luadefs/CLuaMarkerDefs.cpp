/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaMarkerDefs.cpp
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaMarkerDefs.h"
#include "CDummy.h"
#include "lua/CLuaFunctionParser.h"

void CLuaMarkerDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        // Marker functions
        {"createMarker", ArgumentParserWarn<false, CreateMarker>},

        // Marker get functions
        {"getMarkerCount", ArgumentParserWarn<false, GetMarkerCount>},
        {"getMarkerType", ArgumentParserWarn<false, GetMarkerType>},
        {"getMarkerSize", ArgumentParserWarn<false, GetMarkerSize>},
        {"getMarkerColor", ArgumentParserWarn<false, GetMarkerColor>},
        {"getMarkerTarget", ArgumentParserWarn<false, GetMarkerTarget>},
        {"getMarkerIcon", ArgumentParserWarn<false, GetMarkerIcon>},
        {"getMarkerTargetArrowProperties", ArgumentParser<GetMarkerTargetArrowProperties>},

        // Marker set functions
        {"setMarkerType", ArgumentParserWarn<false, SetMarkerType>},
        {"setMarkerSize", ArgumentParserWarn<false, SetMarkerSize>},
        {"setMarkerColor", ArgumentParserWarn<false, SetMarkerColor>},
        {"setMarkerTarget", ArgumentParserWarn<false, SetMarkerTarget>},
        {"setMarkerIcon", ArgumentParserWarn<false, SetMarkerIcon>},
        {"setMarkerTargetArrowProperties", ArgumentParser<SetMarkerTargetArrowProperties>},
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
    lua_classfunction(luaVM, "getTarget", "getMarkerTarget", ArgumentParserWarn<false, OOP_GetMarkerTarget>);
    lua_classfunction(luaVM, "getColor", "getMarkerColor");  // color

    lua_classfunction(luaVM, "setType", "setMarkerType");
    lua_classfunction(luaVM, "setIcon", "setMarkerIcon");
    lua_classfunction(luaVM, "setSize", "setMarkerSize");
    lua_classfunction(luaVM, "setTarget", "setMarkerTarget");
    lua_classfunction(luaVM, "setColor", "setMarkerColor");  // color

    lua_classvariable(luaVM, "markerType", "setMarkerType", "getMarkerType");
    lua_classvariable(luaVM, "icon", "setMarkerIcon", "getMarkerIcon");
    lua_classvariable(luaVM, "size", "setMarkerSize", "getMarkerSize");

    lua_classvariable(luaVM, "target", "setMarkerTarget", "getMarkerTarget", ArgumentParserWarn<false, SetMarkerTarget>,
                      ArgumentParserWarn<false, OOP_GetMarkerTarget>);
    // lua_classvariable ( luaVM, "color", CLuaOOPDefs::SetMarkerColor, CLuaOOPDefs::GetMarkerColor ); color

    lua_registerclass(luaVM, "Marker", "Element");
}

std::variant<CMarker*, bool> CLuaMarkerDefs::CreateMarker(lua_State* luaVM, CVector position, std::optional<std::string> type, std::optional<float> size,
                                                          std::optional<std::uint8_t> red, std::optional<std::uint8_t> green, std::optional<std::uint8_t> blue,
                                                          std::optional<std::uint8_t> alpha, std::optional<std::variant<CElement*, bool>> visibleTo,
                                                          std::optional<bool> ignoreAlphaLimits)
{
    const std::string markerType = type.value_or("default");
    const auto        ucType = static_cast<unsigned char>(CMarkerManager::StringToType(markerType.c_str()));
    if (ucType == CMarker::TYPE_INVALID)
        return false;

    CResource& resource = lua_getownerresource(luaVM);

    CMarker* marker = m_pMarkerManager->Create(resource.GetDynamicElementRoot());
    if (!marker)
        return false;

    SColor color = SColorRGBA(red.value_or(0), green.value_or(0), blue.value_or(255), alpha.value_or(255));

    marker->SetPosition(position);
    marker->SetMarkerType(ucType);
    marker->SetIgnoreAlphaLimits(ignoreAlphaLimits.value_or(false));
    marker->SetColor(color);
    marker->SetSize(size.value_or(4.0f));

    if (visibleTo.has_value())
    {
        if (auto* targetElement = std::get_if<CElement*>(&*visibleTo))
        {
            marker->RemoveVisibleToReference(m_pRootElement);
            marker->AddVisibleToReference(*targetElement);
        }
    }

    if (CColShape* colShape = marker->GetColShape())
        m_pColManager->DoHitDetection(m_pRootElement->GetPosition(), m_pRootElement, colShape, true);

    // Tell everyone about it
    if (resource.IsClientSynced())
        marker->Sync(true);

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(marker);

    return marker;
}

std::uint32_t CLuaMarkerDefs::GetMarkerCount() noexcept
{
    return m_pMarkerManager->Count();
}

std::variant<std::string, bool> CLuaMarkerDefs::GetMarkerType(CMarker* marker)
{
    char szMarkerType[64];
    if (!CMarkerManager::TypeToString(marker->GetMarkerType(), szMarkerType))
        return false;

    return std::string(szMarkerType);
}

float CLuaMarkerDefs::GetMarkerSize(CMarker* marker) noexcept
{
    return marker->GetSize();
}

CLuaMultiReturn<float, float, float, float> CLuaMarkerDefs::GetMarkerColor(CMarker* marker) noexcept
{
    SColor color = marker->GetColor();

    // Check fake alpha for checkpoint and arrow markers when alpha limits are not ignored
    const bool fakeAlpha =
        !marker->AreAlphaLimitsIgnored() && (marker->GetMarkerType() == CMarker::TYPE_CHECKPOINT || marker->GetMarkerType() == CMarker::TYPE_ARROW);

    return CLuaMultiReturn<float, float, float, float>{color.R, color.G, color.B, fakeAlpha ? 255.0f : static_cast<float>(color.A)};
}

std::variant<CLuaMultiReturn<float, float, float>, bool> CLuaMarkerDefs::GetMarkerTarget(CMarker* marker)
{
    if (!marker->HasTarget())
        return false;

    const CVector& target = marker->GetTarget();
    return CLuaMultiReturn<float, float, float>{target.fX, target.fY, target.fZ};
}

std::variant<CVector, bool> CLuaMarkerDefs::OOP_GetMarkerTarget(CMarker* marker)
{
    if (!marker->HasTarget())
        return false;

    return marker->GetTarget();
}

std::variant<std::string, bool> CLuaMarkerDefs::GetMarkerIcon(CMarker* marker)
{
    char szMarkerIcon[64];
    if (!CMarkerManager::IconToString(marker->GetIcon(), szMarkerIcon))
        return false;

    return std::string(szMarkerIcon);
}

bool CLuaMarkerDefs::SetMarkerType(CElement* element, std::string type)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerType(*iter, type);
    }

    if (!IS_MARKER(element))
        return true;

    const auto markerType = static_cast<unsigned char>(CMarkerManager::StringToType(type.c_str()));
    if (markerType == CMarker::TYPE_INVALID)
        return false;

    static_cast<CMarker*>(element)->SetMarkerType(markerType);
    return true;
}

bool CLuaMarkerDefs::SetMarkerSize(CElement* element, float size)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerSize(*iter, size);
    }

    if (!IS_MARKER(element))
        return false;

    static_cast<CMarker*>(element)->SetSize(size);
    return true;
}

bool CLuaMarkerDefs::SetMarkerColor(CElement* element, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerColor(*iter, red, green, blue, alpha);
    }

    if (!IS_MARKER(element))
        return false;

    SColor color;
    color.R = red;
    color.G = green;
    color.B = blue;
    color.A = alpha;

    static_cast<CMarker*>(element)->SetColor(color);
    return true;
}

bool CLuaMarkerDefs::SetMarkerTarget(CElement* element, std::optional<CVector> target)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerTarget(*iter, target);
    }

    if (!IS_MARKER(element))
        return false;

    static_cast<CMarker*>(element)->SetTarget(target ? &*target : nullptr);
    return true;
}

bool CLuaMarkerDefs::SetMarkerIcon(CElement* element, std::string icon)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetMarkerIcon(*iter, icon);
    }

    if (!IS_MARKER(element))
        return false;

    const unsigned char ucIcon = CMarkerManager::StringToIcon(icon.c_str());
    if (ucIcon == CMarker::ICON_INVALID)
        return false;

    CMarker* marker = static_cast<CMarker*>(element);
    if (marker->GetIcon() == ucIcon)
        return false;

    marker->SetIcon(ucIcon);
    return true;
}

static bool ApplyMarkerTargetArrowProperties(CElement* element, const SColor& color, float size)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                ApplyMarkerTargetArrowProperties(*iter, color, size);
    }

    if (!IS_MARKER(element))
        return false;

    CMarker* marker = static_cast<CMarker*>(element);
    if (!marker->HasTarget() || marker->GetMarkerType() != CMarker::TYPE_CHECKPOINT)
        return false;

    marker->SetTargetArrowProperties(color, size);
    return true;
}

bool CLuaMarkerDefs::SetMarkerTargetArrowProperties(CMarker* marker, std::optional<std::uint8_t> r, std::optional<std::uint8_t> g,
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
    CMarker* marker) noexcept
{
    if (!marker->HasTarget() || marker->GetMarkerType() != CMarker::TYPE_CHECKPOINT)
        return false;

    SColor color = marker->GetTargetArrowColor();
    return CLuaMultiReturn<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, float>(color.R, color.G, color.B, color.A, marker->GetTargetArrowSize());
}
