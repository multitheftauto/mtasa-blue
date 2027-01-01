/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaTextDefs.h
 *  PURPOSE:     Lua text display function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CPlayer;
class CTextDisplay;
class CTextItem;

class CLuaTextDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static CTextDisplay* textCreateDisplay(lua_State* luaVM);
    static bool          textDestroyDisplay(lua_State* luaVM, CTextDisplay* textDisplay);
    static CTextItem*    textCreateTextItem(lua_State* luaVM, std::optional<std::string> text, std::optional<float> x, std::optional<float> y,
                                            std::optional<std::variant<std::int32_t, std::string>> priority, std::optional<std::uint8_t> red,
                                            std::optional<std::uint8_t> green, std::optional<std::uint8_t> blue, std::optional<std::uint8_t> alpha,
                                            std::optional<float> scale, std::optional<std::string> horizontalAlign, std::optional<std::string> verticalAlign,
                                            std::optional<std::uint8_t> shadowAlpha);
    static bool          textDestroyTextItem(lua_State* luaVM, CTextItem* textItem);

    static bool                  textDisplayAddText(CTextDisplay* textDisplay, CTextItem* textItem);
    static bool                  textDisplayRemoveText(CTextDisplay* textDisplay, CTextItem* textItem);
    static bool                  textDisplayAddObserver(CTextDisplay* textDisplay, CPlayer* player);
    static bool                  textDisplayRemoveObserver(CTextDisplay* textDisplay, CPlayer* player);
    static bool                  textDisplayIsObserver(CTextDisplay* textDisplay, CPlayer* player);
    static std::vector<CPlayer*> textDisplayGetObservers(CTextDisplay* textDisplay);

    static bool                                                   textItemSetText(CTextItem* textItem, std::string text);
    static std::string                                            textItemGetText(CTextItem* textItem);
    static bool                                                   textItemSetScale(CTextItem* textItem, float scale);
    static float                                                  textItemGetScale(CTextItem* textItem) noexcept;
    static bool                                                   textItemSetPosition(CTextItem* textItem, CVector2D position);
    static CLuaMultiReturn<float, float>                          textItemGetPosition(CTextItem* textItem) noexcept;
    static std::variant<CLuaMultiReturn<float, float>, CVector2D> OOP_textItemGetPosition(lua_State* luaVM, CTextItem* textItem);
    static bool textItemSetColor(CTextItem* textItem, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha);
    static CLuaMultiReturn<float, float, float, float> textItemGetColor(CTextItem* textItem) noexcept;
    static bool                                        textItemSetPriority(CTextItem* textItem, std::variant<std::int32_t, std::string> priority);
    static int                                         textItemGetPriority(CTextItem* textItem) noexcept;
};
