/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaBanDefs.h
 *  PURPOSE:     Lua ban function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CBan;

class CLuaBanDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static std::variant<CBan*, bool> AddBan(std::optional<std::string> ip, std::optional<std::string> username, std::optional<std::string> serial,
                                            std::optional<std::variant<CElement*, std::string>> responsible, std::optional<std::string> reason,
                                            std::optional<std::variant<time_t, std::string>> unbanTime);
    static bool                      RemoveBan(CBan* ban, std::optional<CElement*> responsible);

    static std::vector<CBan*> GetBans();
    static bool               ReloadBanList(lua_State* luaVM);

    static std::variant<std::string, bool> GetBanIP(CBan* ban);
    static std::variant<std::string, bool> GetBanSerial(CBan* ban);
    static std::variant<std::string, bool> GetBanUsername(CBan* ban);
    static std::variant<std::string, bool> GetBanNick(CBan* ban);
    static double                          GetBanTime(CBan* ban) noexcept;
    static double                          GetUnbanTime(CBan* ban) noexcept;
    static std::variant<std::string, bool> GetBanReason(CBan* ban);
    static std::variant<std::string, bool> GetBanAdmin(CBan* ban);

    static bool SetUnbanTime(CBan* ban, time_t unbanTime);
    static bool SetBanReason(CBan* ban, std::string reason);
    static bool SetBanAdmin(CBan* ban, std::string adminName);
    static bool SetBanNick(CBan* ban, std::string nick);

    static bool IsBan(lua_State* luaVM) noexcept;
};
