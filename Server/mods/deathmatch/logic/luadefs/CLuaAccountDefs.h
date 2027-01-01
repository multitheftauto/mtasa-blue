/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaAccountDefs.h
 *  PURPOSE:     Lua function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"
#include "lua/CLuaMultiReturn.h"
#include <unordered_map>
#include <variant>

class CLuaAccountDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    // Log in/out
    static bool LogIn(CPlayer* player, CAccount* account, std::string password);
    static bool LogOut(CPlayer* player);

    // Account get funcs
    static std::variant<CAccount*, bool>                 GetAccount(std::string name, std::optional<std::string> password, std::optional<bool> caseSensitive);
    static std::vector<CAccount*>                        GetAccounts();
    static std::variant<std::string, bool>               GetAccountName(CAccount* account);
    static std::string                                   GetAccountType(CAccount* account);
    static std::variant<CElement*, bool>                 GetAccountPlayer(CAccount* account);
    static bool                                          IsGuestAccount(CAccount* account) noexcept;
    static std::variant<CLuaArgument, bool>              GetAccountData(CAccount* account, std::string key);
    static std::unordered_map<std::string, CLuaArgument> GetAllAccountData(CAccount* account);
    static std::vector<CAccount*>                        GetAccountsByData(std::string dataName, std::string value);
    static std::variant<std::string, bool>               GetAccountSerial(CAccount* account);
    static std::vector<CAccount*>                        GetAccountsBySerial(std::string serial);
    static std::variant<int, bool>                       GetAccountID(CAccount* account);
    static std::variant<CAccount*, bool>                 GetAccountByID(int accountID);
    static std::variant<std::string, bool>               GetAccountIP(CAccount* account);
    static std::vector<CAccount*>                        GetAccountsByIP(std::string ip);

    // Account set funcs
    static std::variant<CAccount*, CLuaMultiReturn<bool, std::string>> AddAccount(std::string name, std::string password,
                                                                                  std::optional<bool> allowCaseVariations);
    static bool                                                        RemoveAccount(CAccount* account);
    static bool SetAccountName(CAccount* account, std::string newName, std::optional<bool> allowCaseVariations);
    static bool SetAccountPassword(CAccount* account, std::string password, std::optional<CAccountPassword::EAccountPasswordType> passwordType);
    static bool SetAccountData(CAccount* account, std::string key, CLuaArgument value);
    static bool CopyAccountData(CAccount* account, CAccount* fromAccount);
    static bool SetAccountSerial(CAccount* account, std::string serial) noexcept;
};
