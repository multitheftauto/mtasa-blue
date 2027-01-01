/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaTextDefs.cpp
 *  PURPOSE:     Lua text display function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaTextDefs.h"
#include "lua/CLuaFunctionParser.h"

void CLuaTextDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"textCreateDisplay", ArgumentParserWarn<false, textCreateDisplay>},
        {"textDestroyDisplay", ArgumentParserWarn<false, textDestroyDisplay>},
        {"textCreateTextItem", ArgumentParserWarn<false, textCreateTextItem>},
        {"textDestroyTextItem", ArgumentParserWarn<false, textDestroyTextItem>},

        {"textDisplayAddText", ArgumentParserWarn<false, textDisplayAddText>},
        {"textDisplayRemoveText", ArgumentParserWarn<false, textDisplayRemoveText>},
        {"textDisplayAddObserver", ArgumentParserWarn<false, textDisplayAddObserver>},
        {"textDisplayRemoveObserver", ArgumentParserWarn<false, textDisplayRemoveObserver>},
        {"textDisplayIsObserver", ArgumentParserWarn<false, textDisplayIsObserver>},
        {"textDisplayGetObservers", ArgumentParserWarn<false, textDisplayGetObservers>},

        {"textItemSetText", ArgumentParserWarn<false, textItemSetText>},
        {"textItemGetText", ArgumentParserWarn<false, textItemGetText>},
        {"textItemSetScale", ArgumentParserWarn<false, textItemSetScale>},
        {"textItemGetScale", ArgumentParserWarn<false, textItemGetScale>},
        {"textItemSetPosition", ArgumentParserWarn<false, textItemSetPosition>},
        {"textItemGetPosition", ArgumentParserWarn<false, textItemGetPosition>},
        {"textItemSetColor", ArgumentParserWarn<false, textItemSetColor>},
        {"textItemGetColor", ArgumentParserWarn<false, textItemGetColor>},
        {"textItemSetPriority", ArgumentParserWarn<false, textItemSetPriority>},
        {"textItemGetPriority", ArgumentParserWarn<false, textItemGetPriority>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaTextDefs::AddClass(lua_State* luaVM)
{
    // TextDisplay class
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "textCreateDisplay");
    lua_classfunction(luaVM, "destroy", "textDestroyDisplay");
    lua_classfunction(luaVM, "addObserver", "textDisplayAddObserver");
    lua_classfunction(luaVM, "removeObserver", "textDisplayRemoveObserver");
    lua_classfunction(luaVM, "addText", "textDisplayAddText");
    lua_classfunction(luaVM, "removeText", "textDisplayRemoveText");

    lua_classfunction(luaVM, "isObserver", "textDisplayIsObserver");
    lua_classfunction(luaVM, "getObservers", "textDisplayGetObservers");

    lua_classvariable(luaVM, "observers", nullptr, "textDisplayGetObservers");

    lua_registerclass(luaVM, "TextDisplay");

    // TextItem class
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "textCreateTextItem");
    lua_classfunction(luaVM, "destroy", "textDestroyTextItem");

    lua_classfunction(luaVM, "getColor", "textItemGetColor");
    lua_classfunction(luaVM, "getPosition", "textItemGetPosition", ArgumentParserWarn<false, OOP_textItemGetPosition>);
    lua_classfunction(luaVM, "getPriority", "textItemGetPriority");
    lua_classfunction(luaVM, "getScale", "textItemGetScale");
    lua_classfunction(luaVM, "getText", "textItemGetText");

    lua_classfunction(luaVM, "setColor", "textItemSetColor");
    lua_classfunction(luaVM, "setPosition", "textItemSetPosition");
    lua_classfunction(luaVM, "setPriority", "textItemSetPriority");
    lua_classfunction(luaVM, "setScale", "textItemSetScale");
    lua_classfunction(luaVM, "setText", "textItemSetText");

    lua_classvariable(luaVM, "priority", "textItemSetPriority", "textItemGetPriority");
    lua_classvariable(luaVM, "scale", "textItemSetScale", "textItemGetScale");
    lua_classvariable(luaVM, "text", "textItemSetText", "textItemGetText");
    lua_classvariable(luaVM, "position", "textItemSetPosition", "textItemGetPosition", ArgumentParserWarn<false, textItemSetPosition>,
                      ArgumentParserWarn<false, OOP_textItemGetPosition>);

    lua_registerclass(luaVM, "TextItem");
}

CTextDisplay* CLuaTextDefs::textCreateDisplay(lua_State* luaVM)
{
    return lua_getownercluamain(luaVM).CreateDisplay();
}

bool CLuaTextDefs::textDestroyDisplay(lua_State* luaVM, CTextDisplay* textDisplay)
{
    lua_getownercluamain(luaVM).DestroyDisplay(textDisplay);
    return true;
}

CTextItem* CLuaTextDefs::textCreateTextItem(lua_State* luaVM, std::optional<std::string> text, std::optional<float> x, std::optional<float> y,
                                            std::optional<std::variant<std::int32_t, std::string>> priority, std::optional<std::uint8_t> red,
                                            std::optional<std::uint8_t> green, std::optional<std::uint8_t> blue, std::optional<std::uint8_t> alpha,
                                            std::optional<float> scale, std::optional<std::string> horizontalAlign, std::optional<std::string> verticalAlign,
                                            std::optional<std::uint8_t> shadowAlpha)
{
    int priorityValue = PRIORITY_LOW;
    if (priority.has_value())
    {
        if (const auto* priorityName = std::get_if<std::string>(&*priority))
        {
            if (*priorityName == "high")
                priorityValue = PRIORITY_HIGH;
            else if (*priorityName == "medium")
                priorityValue = PRIORITY_MEDIUM;
        }
        else
        {
            priorityValue = std::get<std::int32_t>(*priority);
        }
    }

    const std::string horizontalAlignment = horizontalAlign.value_or("left");
    const std::string verticalAlignment = verticalAlign.value_or("top");

    unsigned char format = 0;
    if (horizontalAlignment == "center")
        format |= 0x00000001;  // DT_CENTER
    else if (horizontalAlignment == "right")
        format |= 0x00000002;  // DT_RIGHT

    if (verticalAlignment == "center")
        format |= 0x00000004;  // DT_VCENTER
    else if (verticalAlignment == "bottom")
        format |= 0x00000008;  // DT_BOTTOM

    const std::string itemText = text.value_or("");
    SColor            color = SColorRGBA(red.value_or(255), green.value_or(255), blue.value_or(255), alpha.value_or(255));

    return lua_getownercluamain(luaVM).CreateTextItem(itemText.c_str(), x.value_or(0.5f), y.value_or(0.5f), static_cast<eTextPriority>(priorityValue), color,
                                                      scale.value_or(1.0f), format, shadowAlpha.value_or(0));
}

bool CLuaTextDefs::textDestroyTextItem(lua_State* luaVM, CTextItem* textItem)
{
    lua_getownercluamain(luaVM).DestroyTextItem(textItem);
    return true;
}

bool CLuaTextDefs::textDisplayAddText(CTextDisplay* textDisplay, CTextItem* textItem)
{
    textDisplay->Add(textItem);
    return true;
}

bool CLuaTextDefs::textDisplayRemoveText(CTextDisplay* textDisplay, CTextItem* textItem)
{
    textDisplay->Remove(textItem);
    return true;
}

bool CLuaTextDefs::textDisplayAddObserver(CTextDisplay* textDisplay, CPlayer* player)
{
    textDisplay->AddObserver(player);
    return true;
}

bool CLuaTextDefs::textDisplayRemoveObserver(CTextDisplay* textDisplay, CPlayer* player)
{
    textDisplay->RemoveObserver(player);
    return true;
}

bool CLuaTextDefs::textDisplayIsObserver(CTextDisplay* textDisplay, CPlayer* player)
{
    return textDisplay->IsObserver(player);
}

std::vector<CPlayer*> CLuaTextDefs::textDisplayGetObservers(CTextDisplay* textDisplay)
{
    return textDisplay->GetObservers();
}

bool CLuaTextDefs::textItemSetText(CTextItem* textItem, std::string text)
{
    textItem->SetText(text.c_str());
    return true;
}

std::string CLuaTextDefs::textItemGetText(CTextItem* textItem)
{
    return std::string(textItem->GetText());
}

bool CLuaTextDefs::textItemSetScale(CTextItem* textItem, float scale)
{
    textItem->SetScale(scale);
    return true;
}

float CLuaTextDefs::textItemGetScale(CTextItem* textItem) noexcept
{
    return textItem->GetScale();
}

bool CLuaTextDefs::textItemSetPosition(CTextItem* textItem, CVector2D position)
{
    textItem->SetPosition(position);
    return true;
}

CLuaMultiReturn<float, float> CLuaTextDefs::textItemGetPosition(CTextItem* textItem) noexcept
{
    const CVector2D& position = textItem->GetPosition();
    return CLuaMultiReturn<float, float>{position.fX, position.fY};
}

std::variant<CLuaMultiReturn<float, float>, CVector2D> CLuaTextDefs::OOP_textItemGetPosition(lua_State* luaVM, CTextItem* textItem)
{
    const CVector2D& vecPosition = textItem->GetPosition();

    // Keep returning two floats when the caller assigns two results
    if (lua_ncallresult(luaVM) == 2)
        return CLuaMultiReturn<float, float>(vecPosition.fX, vecPosition.fY);

    return vecPosition;
}

bool CLuaTextDefs::textItemSetColor(CTextItem* textItem, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha)
{
    SColor color;
    color.R = red;
    color.G = green;
    color.B = blue;
    color.A = alpha;

    textItem->SetColor(color);
    return true;
}

CLuaMultiReturn<float, float, float, float> CLuaTextDefs::textItemGetColor(CTextItem* textItem) noexcept
{
    SColor color = textItem->GetColor();
    return CLuaMultiReturn<float, float, float, float>{color.R, color.G, color.B, color.A};
}

bool CLuaTextDefs::textItemSetPriority(CTextItem* textItem, std::variant<std::int32_t, std::string> priority)
{
    int priorityValue = PRIORITY_LOW;
    if (const auto* priorityNumber = std::get_if<std::int32_t>(&priority))
    {
        priorityValue = *priorityNumber;
    }
    else
    {
        const auto& priorityName = std::get<std::string>(priority);
        if (priorityName == "high")
            priorityValue = PRIORITY_HIGH;
        else if (priorityName == "medium")
            priorityValue = PRIORITY_MEDIUM;
    }

    textItem->SetPriority(static_cast<eTextPriority>(priorityValue));
    return true;
}

int CLuaTextDefs::textItemGetPriority(CTextItem* textItem) noexcept
{
    return static_cast<int>(textItem->GetPriority());
}
