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
#include "CGame.h"
#include "lua/CLuaFunctionParser.h"

void CLuaVoiceDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"isVoiceEnabled", ArgumentParserWarn<false, IsVoiceEnabled>},
        {"setPlayerVoiceBroadcastTo", ArgumentParserWarn<false, SetPlayerVoiceBroadcastTo>},
        {"setPlayerVoiceIgnoreFrom", ArgumentParserWarn<false, SetPlayerVoiceIgnoreFrom>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

bool CLuaVoiceDefs::IsVoiceEnabled() noexcept
{
    return g_pGame->GetConfig()->IsVoiceEnabled();
}

bool CLuaVoiceDefs::SetPlayerVoiceBroadcastTo(CPlayer* player, std::optional<std::variant<CElement*, std::vector<CElement*>>> broadcastTo)
{
    if (!broadcastTo.has_value())
    {
        player->SetVoiceBroadcastTo(nullptr);
        return true;
    }

    if (auto* element = std::get_if<CElement*>(&*broadcastTo))
    {
        player->SetVoiceBroadcastTo(*element);
        return true;
    }

    const auto& elements = std::get<std::vector<CElement*>>(*broadcastTo);
    player->SetVoiceBroadcastTo(std::list<CElement*>(elements.begin(), elements.end()));
    return true;
}

bool CLuaVoiceDefs::SetPlayerVoiceIgnoreFrom(CPlayer* player, std::optional<std::variant<CElement*, std::vector<CElement*>>> ignoreFrom)
{
    if (!ignoreFrom.has_value())
    {
        player->SetVoiceIgnoredElement(nullptr);
        return true;
    }

    if (auto* element = std::get_if<CElement*>(&*ignoreFrom))
    {
        player->SetVoiceIgnoredElement(*element);
        return true;
    }

    const auto& elements = std::get<std::vector<CElement*>>(*ignoreFrom);
    player->SetVoiceIgnoredList(std::list<CElement*>(elements.begin(), elements.end()));
    return true;
}
