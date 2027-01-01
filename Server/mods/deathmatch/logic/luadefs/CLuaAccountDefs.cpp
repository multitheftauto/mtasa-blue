/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaAccountDefs.cpp
 *  PURPOSE:     Lua function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaAccountDefs.h"
#include "lua/CLuaFunctionParser.h"

void CLuaAccountDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        // Log in/out funcs
        {"logIn", ArgumentParserWarn<false, LogIn>},
        {"logOut", ArgumentParserWarn<false, LogOut>},

        // Account get functions
        {"getAccountName", ArgumentParserWarn<false, GetAccountName>},
        {"getAccountType", ArgumentParser<GetAccountType>},
        {"getAccountPlayer", ArgumentParserWarn<false, GetAccountPlayer>},
        {"isGuestAccount", ArgumentParserWarn<false, IsGuestAccount>},
        {"getAccountData", ArgumentParserWarn<false, GetAccountData>},
        {"getAllAccountData", ArgumentParserWarn<false, GetAllAccountData>},
        {"getAccount", ArgumentParserWarn<false, GetAccount>},
        {"getAccounts", ArgumentParserWarn<false, GetAccounts>},
        {"getAccountsByData", ArgumentParserWarn<false, GetAccountsByData>},
        {"getAccountSerial", ArgumentParserWarn<false, GetAccountSerial>},
        {"getAccountsBySerial", ArgumentParserWarn<false, GetAccountsBySerial>},
        {"getAccountID", ArgumentParserWarn<false, GetAccountID>},
        {"getAccountByID", ArgumentParserWarn<false, GetAccountByID>},
        {"getAccountIP", ArgumentParserWarn<false, GetAccountIP>},
        {"getAccountsByIP", ArgumentParserWarn<false, GetAccountsByIP>},

        // Account set functions
        {"addAccount", ArgumentParserWarn<false, AddAccount>},
        {"removeAccount", ArgumentParserWarn<false, RemoveAccount>},
        {"setAccountPassword", ArgumentParserWarn<false, SetAccountPassword>},
        {"setAccountSerial", ArgumentParser<SetAccountSerial>},
        {"setAccountData", ArgumentParserWarn<false, SetAccountData>},
        {"setAccountName", ArgumentParserWarn<false, SetAccountName>},
        {"copyAccountData", ArgumentParserWarn<false, CopyAccountData>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaAccountDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "getAll", "getAccounts");
    lua_classfunction(luaVM, "getAllByData", "getAccountsByData");
    lua_classfunction(luaVM, "getAllBySerial", "getAccountsBySerial");
    lua_classfunction(luaVM, "getAllByIP", "getAccountsByIP");
    lua_classfunction(luaVM, "getFromPlayer", "getPlayerAccount");
    lua_classfunction(luaVM, "logPlayerOut", "logOut");

    lua_classfunction(luaVM, "create", "getAccount");
    lua_classfunction(luaVM, "add", "addAccount");
    lua_classfunction(luaVM, "copyDataFrom", "copyAccountData");
    lua_classfunction(luaVM, "remove", "removeAccount");

    lua_classfunction(luaVM, "setData", "setAccountData");
    lua_classfunction(luaVM, "setPassword", "setAccountPassword");
    lua_classfunction(luaVM, "setName", "setAccountName");
    lua_classfunction(luaVM, "setSerial", "setAccountSerial");

    lua_classfunction(luaVM, "getSerial", "getAccountSerial");
    lua_classfunction(luaVM, "getIP", "getAccountIP");
    lua_classfunction(luaVM, "getID", "getAccountID");
    lua_classfunction(luaVM, "getData", "getAccountData");
    lua_classfunction(luaVM, "getAllData", "getAllAccountData");
    lua_classfunction(luaVM, "getName", "getAccountName");
    lua_classfunction(luaVM, "getType", "getAccountType");
    lua_classfunction(luaVM, "getPlayer", "getAccountPlayer");
    lua_classfunction(luaVM, "isGuest", "isGuestAccount");

    lua_classvariable(luaVM, "serial", "setAccountSerial", "getAccountSerial");
    lua_classvariable(luaVM, "name", "setAccountName", "getAccountName");
    lua_classvariable(luaVM, "id", nullptr, "getAccountID");
    lua_classvariable(luaVM, "ip", nullptr, "getAccountIP");
    lua_classvariable(luaVM, "player", nullptr, "getAccountPlayer");
    lua_classvariable(luaVM, "guest", nullptr, "isGuestAccount");
    lua_classvariable(luaVM, "password", "setAccountPassword", nullptr);
    lua_classvariable(luaVM, "data", nullptr, "getAllAccountData");

    lua_registerclass(luaVM, "Account");
}

std::variant<std::string, bool> CLuaAccountDefs::GetAccountName(CAccount* account)
{
    //  string getAccountName ( account theAccount )
    const std::string name = account->GetName();
    if (name.empty())
        return false;

    return name;
}

std::string CLuaAccountDefs::GetAccountType(CAccount* account)
{
    switch (account->GetType())
    {
        case EAccountType::Guest:
            return "guest";
        case EAccountType::Console:
            return "console";
        case EAccountType::Player:
            return "player";
        default:
            return "unknown";
    }
}

std::variant<CElement*, bool> CLuaAccountDefs::GetAccountPlayer(CAccount* account)
{
    //  player getAccountPlayer ( account theAccount )
    CClient* client = account->GetClient();
    if (!client)
        return false;

    return client->GetElement();
}

bool CLuaAccountDefs::IsGuestAccount(CAccount* account) noexcept
{
    //  bool isGuestAccount ( account theAccount )
    return !account->IsRegistered();
}

std::variant<CLuaArgument, bool> CLuaAccountDefs::GetAccountData(CAccount* account, std::string key)
{
    //  string getAccountData ( account theAccount, string key )
    if (auto argument = m_pAccountManager->GetAccountData(account, key.c_str()))
        return *argument;

    return false;
}

std::unordered_map<std::string, CLuaArgument> CLuaAccountDefs::GetAllAccountData(CAccount* account)
{
    //  string getAllAccountData ( account theAccount )
    return m_pAccountManager->GetAllAccountDataMap(account);
}

std::variant<CAccount*, bool> CLuaAccountDefs::GetAccount(std::string name, std::optional<std::string> password, std::optional<bool> caseSensitive)
{
    //  account getAccount ( string username, [ string password ] )
    CAccount* account = m_pAccountManager->Get(name.c_str(), password ? password->c_str() : nullptr, caseSensitive.value_or(true));
    if (!account || (password && !account->IsPassword(*password)))
        return false;

    return account;
}

std::vector<CAccount*> CLuaAccountDefs::GetAccounts()
{
    std::vector<CAccount*> accounts;

    for (auto iter = m_pAccountManager->IterBegin(); iter != m_pAccountManager->IterEnd(); ++iter)
    {
        CAccount* account = *iter;
        if (account->IsRegistered() && !account->IsConsoleAccount())
            accounts.emplace_back(account);
    }

    return accounts;
}

std::vector<CAccount*> CLuaAccountDefs::GetAccountsByData(std::string dataName, std::string value)
{
    //  table getAccountsByData ( string dataName, string value )
    std::vector<CAccount*> accounts;
    m_pAccountManager->GetAccountsByData(dataName, value, accounts);

    return accounts;
}

std::variant<std::string, bool> CLuaAccountDefs::GetAccountSerial(CAccount* account)
{
    //  string getAccountSerial ( account theAccount )
    if (!account->IsRegistered())
        return false;

    return account->GetSerial();
}

std::vector<CAccount*> CLuaAccountDefs::GetAccountsBySerial(std::string serial)
{
    //  table getAccountsBySerial ( string serial )
    std::vector<CAccount*> accounts;
    m_pAccountManager->GetAccountsBySerial(serial, accounts);

    return accounts;
}

std::variant<int, bool> CLuaAccountDefs::GetAccountID(CAccount* account)
{
    // int getAccountID ( account theAccount )
    if (!account->IsRegistered())
        return false;

    return account->GetID();
}

std::variant<CAccount*, bool> CLuaAccountDefs::GetAccountByID(int accountID)
{
    // account getAccountByID ( int ID )
    CAccount* account = m_pAccountManager->GetAccountByID(accountID);
    if (!account)
        return false;

    return account;
}

std::variant<std::string, bool> CLuaAccountDefs::GetAccountIP(CAccount* account)
{
    //  string getAccountIP ( account theAccount )
    if (!account->IsRegistered())
        return false;

    return account->GetIP();
}

std::vector<CAccount*> CLuaAccountDefs::GetAccountsByIP(std::string ip)
{
    //  table getAccountsByIP ( string ip )
    std::vector<CAccount*> accounts;
    m_pAccountManager->GetAccountsByIP(ip, accounts);

    return accounts;
}

std::variant<CAccount*, CLuaMultiReturn<bool, std::string>> CLuaAccountDefs::AddAccount(std::string name, std::string password,
                                                                                        std::optional<bool> allowCaseVariations)
{
    //  account addAccount ( string name, string pass[, bool allowCaseVariations = false ] )
    if (!allowCaseVariations.value_or(false))
    {
        std::string caseVariation = m_pAccountManager->GetActiveCaseVariation(name);
        if (!caseVariation.empty())
            return CLuaMultiReturn<bool, std::string>(false, "Already an account using a case variation of that name ('" + caseVariation + "')");
    }

    if (m_pAccountManager->Get(name.c_str()) != nullptr)
        return CLuaMultiReturn<bool, std::string>(false, "Account already exists");

    if (!CAccountManager::IsValidNewAccountName(name))
        return CLuaMultiReturn<bool, std::string>(false, "Name invalid");

    if (!CAccountManager::IsValidNewPassword(password))
        return CLuaMultiReturn<bool, std::string>(false, "Password invalid");

    CAccount* account = m_pAccountManager->AddNewPlayerAccount(name, password);
    if (!account)
        return CLuaMultiReturn<bool, std::string>(false, "");

    return account;
}

bool CLuaAccountDefs::RemoveAccount(CAccount* account)
{
    //  bool removeAccount ( account theAccount )
    if (!account->IsRegistered())
        return false;

    if (CClient* client = account->GetClient())
    {
        if (!m_pAccountManager->LogOut(client, nullptr))
            throw LuaFunctionError("Unable to remove account as unable to log out client. (Maybe onPlayerLogout is cancelled)");

        client->SendEcho("You were logged out of your account due to it being deleted");
    }

    return m_pAccountManager->RemoveAccount(account);
}

bool CLuaAccountDefs::SetAccountName(CAccount* account, std::string newName, std::optional<bool> allowCaseVariations)
{
    //  bool setAccountName ( account theAccount, string name[, bool allowCaseVariations = false ] )
    if (newName.empty() || !account->IsRegistered())
        return false;

    if (!allowCaseVariations.value_or(false) && !m_pAccountManager->GetActiveCaseVariation(newName).empty())
        return false;

    if (m_pAccountManager->Get(newName.c_str()) != nullptr || !CAccountManager::IsValidNewAccountName(newName))
        return false;

    CLuaArguments arguments;
    arguments.PushAccount(account);
    arguments.PushString(account->GetName());
    arguments.PushString(newName);
    if (!m_pRootElement->CallEvent("onAccountNameChange", arguments))
        return false;

    account->SetName(newName);

    return true;
}

bool CLuaAccountDefs::SetAccountPassword(CAccount* account, std::string password, std::optional<CAccountPassword::EAccountPasswordType> passwordType)
{
    //  bool setAccountPassword ( account theAccount, string password )
    if (password.empty() || !account->IsRegistered())
        return false;

    const CAccountPassword::EAccountPasswordType type = passwordType.value_or(CAccountPassword::PLAINTEXT);

    if (!((type == CAccountPassword::PLAINTEXT && CAccountManager::IsValidNewPassword(password)) ||
          (type == CAccountPassword::MD5 && password.length() == 32) || (type == CAccountPassword::SHA256 && password.length() == 64 + 32 + 1)))
        return false;

    account->SetPassword(password);

    return true;
}

bool CLuaAccountDefs::SetAccountData(CAccount* account, std::string key, CLuaArgument value)
{
    //  bool setAccountData ( account theAccount, string key, string value )
    SString argumentAsString;
    value.GetAsString(argumentAsString);

    CLuaArguments arguments;
    arguments.PushAccount(account);
    arguments.PushString(key);
    arguments.PushString(argumentAsString);
    if (!m_pRootElement->CallEvent("onAccountDataChange", arguments))
        return false;

    return m_pAccountManager->SetAccountData(account, key.c_str(), argumentAsString, value.GetType());
}

bool CLuaAccountDefs::CopyAccountData(CAccount* account, CAccount* fromAccount)
{
    //  bool copyAccountData ( account theAccount, account fromAccount )
    m_pAccountManager->CopyAccountData(fromAccount, account);

    return true;
}

bool CLuaAccountDefs::SetAccountSerial(CAccount* account, std::string serial) noexcept
{
    if (account && account->IsRegistered())
        return account->SetAccountSerial(serial);

    return false;
}

bool CLuaAccountDefs::LogIn(CPlayer* player, CAccount* account, std::string password)
{
    //  bool logIn ( player thePlayer, account theAccount, string thePassword )
    return m_pAccountManager->LogIn(player, player, account->GetName(), password.c_str());
}

bool CLuaAccountDefs::LogOut(CPlayer* player)
{
    //  bool logOut ( player thePlayer )
    return m_pAccountManager->LogOut(player, player);
}
