/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaVoiceDefs.cpp
 *  PURPOSE:     Lua Voice function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaVoiceDefs.h"
#include "lua/CLuaFunctionParser.h"

void CLuaVoiceDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"isVoiceEnabled", ArgumentParserWarn<false, IsVoiceEnabled>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

bool CLuaVoiceDefs::IsVoiceEnabled() noexcept
{
    return g_pClientGame->GetVoiceRecorder()->IsEnabled();
}
