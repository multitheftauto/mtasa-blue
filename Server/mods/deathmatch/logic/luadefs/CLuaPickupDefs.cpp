/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaPickupDefs.cpp
 *  PURPOSE:     Lua pickup definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaPickupDefs.h"
#include "CDummy.h"
#include "lua/CLuaFunctionParser.h"
#include "packets/CElementRPCPacket.h"
#include "packets/CEntityAddPacket.h"

std::variant<CPickup*, bool> CLuaPickupDefs::CreatePickup(lua_State* luaVM, CVector position, std::uint8_t type, double value,
                                                          std::optional<std::uint32_t> respawnInterval, std::optional<double> ammo)
{
    CResource& resource = lua_getownerresource(luaVM);
    CPickup*   pickup = nullptr;

    if (type == CPickup::ARMOR || type == CPickup::HEALTH)
    {
        if (value >= 0 && value <= 100)
        {
            pickup = m_pPickupManager->Create(resource.GetDynamicElementRoot());
            if (pickup)
                pickup->SetAmount(static_cast<float>(value));
        }
    }
    else if (type == CPickup::WEAPON)
    {
        const unsigned char weaponId = static_cast<unsigned char>(value);
        if (CPickupManager::IsValidWeaponID(weaponId))
        {
            const double   ammoValue = ammo.value_or(50.0);
            unsigned short weaponAmmo = static_cast<unsigned short>(ammoValue);
            if (ammoValue > 9999)
                weaponAmmo = 9999;

            pickup = m_pPickupManager->Create(resource.GetDynamicElementRoot());
            if (pickup)
            {
                pickup->SetWeaponType(weaponId);
                pickup->SetAmmo(weaponAmmo);
            }
        }
    }
    else if (type == CPickup::CUSTOM)
    {
        const unsigned short model = static_cast<unsigned short>(value);
        if (CObjectManager::IsValidModel(model))
        {
            pickup = m_pPickupManager->Create(resource.GetDynamicElementRoot());
            if (pickup)
                pickup->SetModel(model);
        }
    }

    if (!pickup)
        return false;

    pickup->SetPickupType(type);
    pickup->SetRespawnIntervals(respawnInterval.value_or(30000));
    pickup->SetPosition(position);

    if (resource.IsClientSynced())
    {
        CEntityAddPacket packet;
        packet.Add(pickup);
        m_pPlayerManager->BroadcastOnlyJoined(packet);
    }

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(pickup);

    return pickup;
}

auto CLuaPickupDefs::GetPickupType(CPickup* pickup) noexcept
{
    return static_cast<std::uint8_t>(pickup->GetPickupType());
}

auto CLuaPickupDefs::GetPickupWeapon(CPickup* pickup) noexcept
{
    return static_cast<std::uint8_t>(pickup->GetWeaponType());
}

auto CLuaPickupDefs::GetPickupAmount(CPickup* pickup) noexcept
{
    return pickup->GetAmount();
}

auto CLuaPickupDefs::GetPickupAmmo(CPickup* pickup) noexcept
{
    return static_cast<std::uint16_t>(pickup->GetAmmo());
}

auto CLuaPickupDefs::GetPickupRespawnInterval(CPickup* pickup) noexcept
{
    return static_cast<std::uint32_t>(pickup->GetRespawnIntervals());
}

auto CLuaPickupDefs::IsPickupSpawned(CPickup* pickup) noexcept
{
    return pickup->IsSpawned();
}

bool CLuaPickupDefs::SetPickupType(CElement* element, std::uint8_t type, double value, std::optional<double> ammo)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetPickupType(*iter, type, value, ammo);
    }

    if (!IS_PICKUP(element))
        return false;

    CPickup* pickup = static_cast<CPickup*>(element);

    if (type == CPickup::ARMOR || type == CPickup::HEALTH)
    {
        if (value >= 0 && value <= 100)
        {
            pickup->SetPickupType(type);
            pickup->SetAmount(static_cast<float>(value));

            CBitStream bitStream;
            bitStream.pBitStream->Write(type);
            bitStream.pBitStream->Write(static_cast<float>(value));
            m_pPlayerManager->BroadcastOnlyJoined(CElementRPCPacket(pickup, SET_PICKUP_TYPE, *bitStream.pBitStream));

            return true;
        }
    }
    else if (type == CPickup::WEAPON)
    {
        const unsigned char weaponId = static_cast<unsigned char>(value);
        if (CPickupManager::IsValidWeaponID(weaponId))
        {
            const double   ammoValue = ammo.value_or(0.0);
            unsigned short weaponAmmo = static_cast<unsigned short>(ammoValue);
            if (ammoValue > 9999)
                weaponAmmo = 9999;

            pickup->SetPickupType(type);
            pickup->SetWeaponType(weaponId);
            pickup->SetAmmo(weaponAmmo);

            CBitStream bitStream;
            bitStream.pBitStream->Write(type);
            bitStream.pBitStream->Write(weaponId);
            bitStream.pBitStream->Write(weaponAmmo);
            m_pPlayerManager->BroadcastOnlyJoined(CElementRPCPacket(pickup, SET_PICKUP_TYPE, *bitStream.pBitStream));

            return true;
        }
    }
    else if (type == CPickup::CUSTOM)
    {
        const unsigned short model = static_cast<unsigned short>(value);
        if (CObjectManager::IsValidModel(model))
        {
            pickup->SetPickupType(type);
            pickup->SetModel(model);

            CBitStream bitStream;
            bitStream.pBitStream->Write(type);
            bitStream.pBitStream->Write(model);
            m_pPlayerManager->BroadcastOnlyJoined(CElementRPCPacket(pickup, SET_PICKUP_TYPE, *bitStream.pBitStream));

            return true;
        }
    }

    return false;
}

bool CLuaPickupDefs::SetPickupRespawnInterval(CElement* element, std::uint32_t interval)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetPickupRespawnInterval(*iter, interval);
    }

    if (element->GetType() != CElement::PICKUP)
        return false;

    static_cast<CPickup*>(element)->SetRespawnIntervals(interval);
    return true;
}

bool CLuaPickupDefs::UsePickup(CElement* element, CPlayer* player)
{
    if (element->CountChildren() && element->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = element->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                UsePickup(*iter, player);
    }

    if (element->GetType() != CElement::PICKUP)
        return false;

    CPickup* pickup = static_cast<CPickup*>(element);
    if (!pickup->CanUse(*player, false))
        return false;

    pickup->Use(*player);
    return true;
}

void CLuaPickupDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        // Create/destroy
        {"createPickup", ArgumentParserWarn<false, CreatePickup>},

        // Get
        {"getPickupType", ArgumentParserWarn<false, GetPickupType>},
        {"getPickupWeapon", ArgumentParserWarn<false, GetPickupWeapon>},
        {"getPickupAmount", ArgumentParserWarn<false, GetPickupAmount>},
        {"getPickupAmmo", ArgumentParserWarn<false, GetPickupAmmo>},
        {"getPickupRespawnInterval", ArgumentParserWarn<false, GetPickupRespawnInterval>},
        {"isPickupSpawned", ArgumentParserWarn<false, IsPickupSpawned>},

        // Set
        {"setPickupType", ArgumentParserWarn<false, SetPickupType>},
        {"setPickupRespawnInterval", ArgumentParserWarn<false, SetPickupRespawnInterval>},
        {"usePickup", ArgumentParserWarn<false, UsePickup>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaPickupDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createPickup");
    lua_classfunction(luaVM, "use", "usePickup");

    lua_classfunction(luaVM, "getAmmo", "getPickupAmmo");
    lua_classfunction(luaVM, "getAmount", "getPickupAmount");
    lua_classfunction(luaVM, "getWeapon", "getPickupWeapon");
    lua_classfunction(luaVM, "getRespawnInterval", "getPickupRespawnInterval");
    lua_classfunction(luaVM, "getType", "getPickupType");
    lua_classfunction(luaVM, "setType", "setPickupType");
    lua_classfunction(luaVM, "setRespawnInterval", "setPickupRespawnInterval");

    lua_classvariable(luaVM, "ammo", nullptr, "getPickupAmmo");
    lua_classvariable(luaVM, "amount", nullptr, "getPickupAmount");
    lua_classvariable(luaVM, "spawned", nullptr, "isPickupSpawned");
    lua_classvariable(luaVM, "weapon", nullptr, "getPickupWeapon");
    lua_classvariable(luaVM, "type", "setPickupType", "getPickupType");
    lua_classvariable(luaVM, "respawnInterval", "setPickupRespawnInterval", "getPickupRespawnInterval");

    lua_registerclass(luaVM, "Pickup", "Element");
}
