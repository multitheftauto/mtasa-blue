/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaBanDefs.cpp
 *  PURPOSE:     Lua ban function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaBanDefs.h"
#include "CBan.h"
#include "CGame.h"
#include "CBanManager.h"
#include "packets/CPlayerDisconnectedPacket.h"
#include "lua/CLuaFunctionParser.h"

void CLuaBanDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"addBan", ArgumentParserWarn<false, AddBan>},
        {"removeBan", ArgumentParserWarn<false, RemoveBan>},

        {"getBans", ArgumentParserWarn<false, GetBans>},
        {"reloadBans", ArgumentParserWarn<false, ReloadBanList>},

        {"getBanIP", ArgumentParserWarn<false, GetBanIP>},
        {"getBanSerial", ArgumentParserWarn<false, GetBanSerial>},
        {"getBanUsername", ArgumentParserWarn<false, GetBanUsername>},
        {"getBanNick", ArgumentParserWarn<false, GetBanNick>},
        {"getBanTime", ArgumentParserWarn<false, GetBanTime>},
        {"getUnbanTime", ArgumentParserWarn<false, GetUnbanTime>},
        {"getBanReason", ArgumentParserWarn<false, GetBanReason>},
        {"getBanAdmin", ArgumentParserWarn<false, GetBanAdmin>},

        {"setUnbanTime", ArgumentParserWarn<false, SetUnbanTime>},
        {"setBanReason", ArgumentParserWarn<false, SetBanReason>},
        {"setBanAdmin", ArgumentParserWarn<false, SetBanAdmin>},
        {"setBanNick", ArgumentParserWarn<false, SetBanNick>},
        {"isBan", ArgumentParserWarn<false, IsBan>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaBanDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "addBan");
    lua_classfunction(luaVM, "getList", "getBans");
    lua_classfunction(luaVM, "reload", "reloadBans");

    lua_classfunction(luaVM, "remove", "removeBan");
    lua_classfunction(luaVM, "getAdmin", "getBanAdmin");
    lua_classfunction(luaVM, "getIP", "getBanIP");
    lua_classfunction(luaVM, "getNick", "getBanNick");
    lua_classfunction(luaVM, "getReason", "getBanReason");
    lua_classfunction(luaVM, "getSerial", "getBanSerial");
    lua_classfunction(luaVM, "getTime", "getBanTime");
    lua_classfunction(luaVM, "getUnbanTime", "getUnbanTime");

    lua_classfunction(luaVM, "setUnbanTime", "setUnbanTime");
    lua_classfunction(luaVM, "setReason", "setBanReason");
    lua_classfunction(luaVM, "setNick", "setBanNick");
    lua_classfunction(luaVM, "setAdmin", "setBanAdmin");

    lua_classvariable(luaVM, "admin", "setBanAdmin", "getBanAdmin");
    lua_classvariable(luaVM, "ip", nullptr, "getBanIP");
    lua_classvariable(luaVM, "serial", nullptr, "getBanSerial");
    lua_classvariable(luaVM, "time", nullptr, "getBanTime");
    lua_classvariable(luaVM, "unbanTime", "setUnbanTime", "getUnbanTime");
    lua_classvariable(luaVM, "reason", "setBanReason", "getBanReason");
    lua_classvariable(luaVM, "nick", "setBanNick", "getBanNick");

    // Alias for backwards compatibility
    // TODO(qaisjp): it appears this was always documented as ".ip", so perhaps
    // nobody is using this attribute. Consider doing some metrics in the future to find out.
    lua_classvariable(luaVM, "IP", nullptr, "getBanIP");

    lua_registerclass(luaVM, "Ban");
}

std::variant<CBan*, bool> CLuaBanDefs::AddBan(std::optional<std::string> ip, std::optional<std::string> username, std::optional<std::string> serial,
                                              std::optional<std::variant<CElement*, std::string>> responsible, std::optional<std::string> reason,
                                              std::optional<std::variant<time_t, std::string>> unbanTime)
{
    CPlayer* pResponsible = nullptr;
    SString  strResponsible = "Console";

    if (responsible.has_value())
    {
        if (auto* responsibleElement = std::get_if<CElement*>(&*responsible))
        {
            pResponsible = dynamic_cast<CPlayer*>(*responsibleElement);
            if (pResponsible)
                strResponsible = pResponsible->GetNick();
        }
        else
        {
            strResponsible = std::get<std::string>(*responsible).c_str();
        }
    }

    time_t tUnban = 0;
    if (unbanTime.has_value())
    {
        if (auto* timeString = std::get_if<std::string>(&*unbanTime))
            tUnban = atoi(timeString->c_str());
        else
            tUnban = std::get<time_t>(*unbanTime);
    }

    if (tUnban > 0)
        tUnban += time(NULL);

    SString strIP = ip.value_or("").c_str();
    SString strUsername = username.value_or("").c_str();
    SString strSerial = serial.value_or("").c_str();
    SString strReason = reason.value_or("").c_str();

    // Check if the IP, username or serial are specified
    const bool bIPSpecified = strIP.length() > 0;
    const bool bUsernameSpecified = strUsername.length() > 0;
    const bool bSerialSpecified = strSerial.length() == 32;

    // Crop the responsible string if too long
    if (strResponsible.length() > MAX_BAN_RESPONSIBLE_LENGTH)
        strResponsible = strResponsible.substr(0, MAX_BAN_RESPONSIBLE_LENGTH - 3) + "...";

    CBanManager* pBanManager = g_pGame->GetBanManager();
    CBan*        pBan = nullptr;

    // Got an IP?
    if (bIPSpecified && !pBanManager->IsSpecificallyBanned(strIP))
    {
        pBan = pBanManager->AddBan(strIP, strResponsible, strReason, tUnban);
    }
    // If not IP provided make sure a username or serial are there
    else if (bSerialSpecified && !pBanManager->IsSerialBanned(strSerial))
    {
        pBan = pBanManager->AddBan(strResponsible, strReason, tUnban);
    }

    if (!pBan)
        return false;

    // Initialize the details value
    SString strDetails;

    // Check if there's a reason
    size_t sizeReason = strReason.length();
    if (sizeReason >= MIN_BAN_REASON_LENGTH)
    {
        // If it's too long, crop it
        if (sizeReason > MAX_BAN_REASON_LENGTH)
            strReason = strReason.substr(0, MAX_BAN_REASON_LENGTH - 3) + "...";

        // Add reason to the details
        strDetails += " (" + strReason + ")";
    }

    // Check if there's a duration
    SString strDurationDesc = pBan->GetDurationDesc();
    if (strDurationDesc.length())
    {
        // Add duration to the details
        strDetails += " (" + strDurationDesc + ")";
    }

    // Format the responsible element and the reason/duration into the message string
    SString strMessage("%s%s", strResponsible.c_str(), strDetails.c_str());

    // Limit overall length of message
    if (strMessage.length() > 255)
        strMessage = strMessage.substr(0, 255);

    // Set the account or serial if either one is set to be banned
    if (bSerialSpecified)
        pBan->SetSerial(strSerial);

    // Check if we passed a responsible player
    if (pResponsible)
    {
        // Call the event with the responsible player as the source
        CLuaArguments Arguments;
        Arguments.PushBan(pBan);
        pResponsible->CallEvent("onBan", Arguments);
    }
    else
    {
        // Call the event with the root element as the source
        CLuaArguments Arguments;
        Arguments.PushBan(pBan);
        m_pRootElement->CallEvent("onBan", Arguments);
    }

    // Check if script removed the ban
    if (pBan->IsBeingDeleted())
        return false;

    // Log
    if (bIPSpecified)
        CLogger::LogPrintf("BAN: %s was banned by %s%s\n", strIP.c_str(), strResponsible.c_str(), strDetails.c_str());
    else if (bUsernameSpecified)
        CLogger::LogPrintf("BAN: %s was banned by %s%s\n", strUsername.c_str(), strResponsible.c_str(), strDetails.c_str());
    else
        CLogger::LogPrintf("BAN: Serial ban was added by %s%s\n", strResponsible.c_str(), strDetails.c_str());

    // Initialize a variable to indicate whether the ban's nick has been set
    bool bNickSet = false;

    // Loop through players to see if we should kick anyone
    for (auto iter = m_pPlayerManager->IterBegin(); iter != m_pPlayerManager->IterEnd(); iter++)
    {
        CPlayer* const pPlayer = *iter;

        // Default to not banning; if the IP, serial and username don't match, we don't want to kick the guy out
        bool bBan = false;

        // Check if the player's IP matches the specified one, if specified
        if (bIPSpecified)
        {
            bBan = (strIP == pPlayer->GetSourceIP());
        }

        // Check if the player's serial matches the specified one, if specified, and he wasn't banned over IP or username yet
        if (!bBan && bSerialSpecified)
        {
            const std::string& strPlayerSerial = pPlayer->GetSerial();
            bBan = stricmp(strPlayerSerial.c_str(), strSerial.c_str()) == 0;
        }

        // If either the IP, serial or username matched
        if (bBan)
        {
            // Set the nick of the ban if this hasn't been done yet
            if (!bNickSet)
            {
                pBan->SetNick(pPlayer->GetNick());
                bNickSet = true;
            }

            // Call the event
            CLuaArguments Arguments;
            Arguments.PushBan(pBan);

            if (pResponsible)
                Arguments.PushElement(pResponsible);

            // A script can call kickPlayer in the onPlayerBan event, which would
            // show him the 'kicked' message instead of our 'banned' message.
            const bool bLeavingServer = pPlayer->IsLeavingServer();
            pPlayer->SetLeavingServer(true);
            pPlayer->CallEvent("onPlayerBan", Arguments);
            pPlayer->SetLeavingServer(bLeavingServer);

            // Check if script removed the ban
            if (pBan->IsBeingDeleted())
                return false;

            // Tell the player that was banned why. QuitPlayer will delete the player.
            if (!pPlayer->IsLeavingServer())
            {
                time_t                    Duration = pBan->GetBanTimeRemaining();
                CPlayerDisconnectedPacket Packet(CPlayerDisconnectedPacket::BAN, Duration, strMessage.c_str());
                pPlayer->Send(Packet);
                g_pGame->QuitPlayer(**iter, CClient::QUIT_BAN, false, strReason.c_str(), strResponsible.c_str());
            }
        }
    }

    // Save the ban list (at the end of the function so it saves after the nick has been set)
    pBanManager->SaveBanList();

    // Return the ban
    return pBan;
}

bool CLuaBanDefs::RemoveBan(CBan* ban, std::optional<CElement*> responsible)
{
    CPlayer* pResponsible = nullptr;
    if (responsible.has_value())
        pResponsible = dynamic_cast<CPlayer*>(*responsible);

    CLuaArguments Arguments;
    Arguments.PushBan(ban);
    if (pResponsible)
        Arguments.PushElement(pResponsible);
    m_pRootElement->CallEvent("onUnban", Arguments);

    // Check if script removed the ban
    if (ban->IsBeingDeleted())
        return false;

    CLogger::LogPrintf("UNBAN: A ban was removed by %s\n", (pResponsible) ? pResponsible->GetNick() : "Console");

    g_pGame->GetBanManager()->RemoveBan(ban);

    return true;
}

std::vector<CBan*> CLuaBanDefs::GetBans()
{
    std::vector<CBan*> bans;
    CBanManager*       pBanManager = g_pGame->GetBanManager();
    for (auto iter = pBanManager->IterBegin(); iter != pBanManager->IterEnd(); iter++)
        bans.push_back(*iter);

    return bans;
}

bool CLuaBanDefs::ReloadBanList(lua_State* luaVM)
{
    const bool success = g_pGame->GetBanManager()->ReloadBanList();
    if (!success)
        m_pScriptDebugging->LogError(luaVM, "%s: Ban List failed to reload, fix any errors and run again", lua_tostring(luaVM, lua_upvalueindex(1)));

    return success;
}

std::variant<std::string, bool> CLuaBanDefs::GetBanIP(CBan* ban)
{
    if (ban->GetIP().empty())
        return false;

    return ban->GetIP();
}

std::variant<std::string, bool> CLuaBanDefs::GetBanSerial(CBan* ban)
{
    if (ban->GetSerial().empty())
        return false;

    return ban->GetSerial();
}

std::variant<std::string, bool> CLuaBanDefs::GetBanUsername(CBan*)
{
    return false;
}

std::variant<std::string, bool> CLuaBanDefs::GetBanNick(CBan* ban)
{
    if (ban->GetNick().empty())
        return false;

    return ban->GetNick();
}

double CLuaBanDefs::GetBanTime(CBan* ban) noexcept
{
    return static_cast<double>(ban->GetTimeOfBan());
}

double CLuaBanDefs::GetUnbanTime(CBan* ban) noexcept
{
    return static_cast<double>(ban->GetTimeOfUnban());
}

std::variant<std::string, bool> CLuaBanDefs::GetBanReason(CBan* ban)
{
    if (ban->GetReason().empty())
        return false;

    return ban->GetReason();
}

std::variant<std::string, bool> CLuaBanDefs::GetBanAdmin(CBan* ban)
{
    if (ban->GetBanner().empty())
        return false;

    return ban->GetBanner();
}

bool CLuaBanDefs::SetUnbanTime(CBan* ban, time_t unbanTime)
{
    ban->SetTimeOfUnban(unbanTime);
    return true;
}

bool CLuaBanDefs::SetBanReason(CBan* ban, std::string reason)
{
    if (reason.length() > MAX_BAN_REASON_LENGTH)
        ban->SetReason(reason.substr(0, MAX_BAN_REASON_LENGTH - 3) + "...");
    else
        ban->SetReason(reason);

    return true;
}

bool CLuaBanDefs::SetBanAdmin(CBan* ban, std::string adminName)
{
    if (adminName.length() > MAX_BAN_RESPONSIBLE_LENGTH)
        ban->SetBanner(adminName.substr(0, MAX_BAN_RESPONSIBLE_LENGTH - 3) + "...");
    else
        ban->SetBanner(adminName);

    return true;
}

bool CLuaBanDefs::SetBanNick(CBan* ban, std::string nick)
{
    if (nick.length() > MAX_PLAYER_NICK_LENGTH)
        ban->SetNick(nick.substr(0, MAX_PLAYER_NICK_LENGTH - 3) + "...");
    else
        ban->SetNick(nick);

    return true;
}

bool CLuaBanDefs::IsBan(lua_State* luaVM) noexcept
{
    return CLuaFunctionParserBase{}.TypeMatch<CBan*>(luaVM, 1);
}
