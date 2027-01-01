/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaTimerDefs.h
 *  PURPOSE:     Lua function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"
#include "lua/CLuaMultiReturn.h"

class CLuaTimerDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static std::variant<CLuaTimer*, bool> SetTimer(lua_State* luaVM, CLuaFunctionRef luaFunction, double timeInterval, std::uint32_t timesToExecute,
                                                   LuaVarArgs arguments);
    static bool                           KillTimer(lua_State* luaVM, CLuaTimer* timer);
    static bool                           ResetTimer(lua_State* luaVM, CLuaTimer* timer);
    static std::vector<CLuaTimer*>        GetTimers(lua_State* luaVM, std::optional<double> time);
    static bool                           IsTimer(CLuaTimer* timer) noexcept;
    static CLuaMultiReturn<double, std::uint32_t, double> GetTimerDetails(CLuaTimer* timer);

    static bool IsTimerPaused(CLuaTimer* timer) noexcept;
    static bool SetTimerPaused(lua_State* luaVM, CLuaTimer* timer, bool paused);
};
