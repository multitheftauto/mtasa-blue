/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaVoiceDefs.h
 *  PURPOSE:     Lua Voice function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CPlayer;

class CLuaVoiceDefs : public CLuaDefs
{
public:
    static void LoadFunctions();

    static bool IsVoiceEnabled() noexcept;
    static bool SetPlayerVoiceBroadcastTo(CPlayer* player, std::optional<std::variant<CElement*, std::vector<CElement*>>> broadcastTo);
    static bool SetPlayerVoiceIgnoreFrom(CPlayer* player, std::optional<std::variant<CElement*, std::vector<CElement*>>> ignoreFrom);
};
