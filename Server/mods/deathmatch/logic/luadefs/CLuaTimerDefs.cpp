/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaTimerDefs.cpp
 *  PURPOSE:     Lua function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaTimerDefs.h"
#include "lua/CLuaFunctionParser.h"

void CLuaTimerDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"setTimer", ArgumentParserWarn<false, SetTimer>},     {"killTimer", ArgumentParserWarn<false, KillTimer>},
        {"resetTimer", ArgumentParserWarn<false, ResetTimer>}, {"setTimerPaused", ArgumentParser<SetTimerPaused>},
        {"isTimerPaused", ArgumentParser<IsTimerPaused>},      {"getTimers", ArgumentParserWarn<false, GetTimers>},
        {"isTimer", ArgumentParserWarn<false, IsTimer>},       {"getTimerDetails", ArgumentParserWarn<false, GetTimerDetails>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaTimerDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "setTimer");
    lua_classfunction(luaVM, "destroy", "killTimer");
    lua_classfunction(luaVM, "reset", "resetTimer");
    lua_classfunction(luaVM, "isValid", "isTimer");
    lua_classfunction(luaVM, "getDetails", "getTimerDetails");

    lua_classvariable(luaVM, "valid", nullptr, "isTimer");
    lua_classvariable(luaVM, "paused", "setTimerPaused", "isTimerPaused");

    lua_registerclass(luaVM, "Timer");
}

std::variant<CLuaTimer*, bool> CLuaTimerDefs::SetTimer(lua_State* luaVM, CLuaFunctionRef luaFunction, double timeInterval, std::uint32_t timesToExecute,
                                                       LuaVarArgs arguments)
{
    // Check for the minimum interval
    if (timeInterval < LUA_TIMER_MIN_INTERVAL)
        throw LuaFunctionError("Interval is below " MTA_STR(LUA_TIMER_MIN_INTERVAL), true);

    CLuaMain& luaMain = lua_getownercluamain(luaVM);

    CLuaArguments timerArguments = arguments.value_or(CLuaArguments{});
    CLuaTimer*    timer = luaMain.GetTimerManager()->AddTimer(luaFunction, CTickCount(timeInterval), timesToExecute, timerArguments);
    if (!timer)
        return false;

    // Set our timer debug info (in case we don't have any debug info which is usually when you do setTimer(destroyElement, 50, 1) or such)
    timer->SetLuaDebugInfo(m_pScriptDebugging->GetLuaDebugInfo(luaVM));

    return timer;
}

bool CLuaTimerDefs::KillTimer(lua_State* luaVM, CLuaTimer* timer)
{
    lua_getownercluamain(luaVM).GetTimerManager()->RemoveTimer(timer);
    return true;
}

bool CLuaTimerDefs::ResetTimer(lua_State* luaVM, CLuaTimer* timer)
{
    lua_getownercluamain(luaVM).GetTimerManager()->ResetTimer(timer);
    return true;
}

std::vector<CLuaTimer*> CLuaTimerDefs::GetTimers(lua_State* luaVM, std::optional<double> time)
{
    const double timeLimit = time.value_or(0.0);

    std::vector<CLuaTimer*> timers;
    CLuaTimerManager*       timerManager = lua_getownercluamain(luaVM).GetTimerManager();
    const CTickCount        currentTime = CTickCount::Now();
    for (CFastList<CLuaTimer*>::const_iterator iter = timerManager->IterBegin(); iter != timerManager->IterEnd(); ++iter)
    {
        CLuaTimer* timer = *iter;

        // If the time left is less than the time specified, or the time specified is 0
        const CTickCount timeLeft = (timer->GetStartTime() + timer->GetDelay()) - currentTime;
        if (timeLimit == 0 || timeLeft.ToDouble() <= timeLimit)
            timers.push_back(timer);
    }

    return timers;
}

bool CLuaTimerDefs::IsTimer(lua_State* luaVM) noexcept
{
    return CLuaFunctionParserBase{}.TypeMatch<CLuaTimer*>(luaVM, 1);
}

CLuaMultiReturn<double, std::uint32_t, double> CLuaTimerDefs::GetTimerDetails(CLuaTimer* timer)
{
    return CLuaMultiReturn<double, std::uint32_t, double>{timer->GetTimeLeft().ToDouble(), timer->GetRepeats(), timer->GetDelay().ToDouble()};
}

bool CLuaTimerDefs::IsTimerPaused(CLuaTimer* timer) noexcept
{
    return timer->IsPaused();
}

bool CLuaTimerDefs::SetTimerPaused(lua_State* luaVM, CLuaTimer* timer, bool paused)
{
    //  bool setTimerPaused ( timer theTimer, bool paused )
    CLuaMain* luaMain = m_pLuaManager->GetVirtualMachine(luaVM);
    if (!luaMain)
        return false;

    luaMain->GetTimerManager()->SetTimerPaused(timer, paused);
    return true;
}
