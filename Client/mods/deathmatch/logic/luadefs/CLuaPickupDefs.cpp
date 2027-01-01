/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaPickupDefs.cpp
 *  PURPOSE:     Lua definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "lua/CLuaFunctionParser.h"

std::variant<CClientPickup*, bool> CLuaPickupDefs::CreatePickup(lua_State* luaVM, CVector position, std::uint8_t type, double value,
                                                                std::optional<std::uint32_t> respawnInterval, std::optional<double> ammo)
{
    CClientPickup* pickup = nullptr;
    unsigned short model = 0;

    switch (type)
    {
        case CClientPickup::ARMOR:
        case CClientPickup::HEALTH:
        {
            model = type == CClientPickup::ARMOR ? CClientPickupManager::GetArmorModel() : CClientPickupManager::GetHealthModel();
            if (value >= 0 && value <= 100)
            {
                pickup = new CClientPickup(m_pManager, INVALID_ELEMENT_ID, model, position);
                pickup->m_fAmount = static_cast<float>(value);
            }
            break;
        }
        case CClientPickup::WEAPON:
        {
            const unsigned char weaponId = static_cast<unsigned char>(value);
            if (CClientPickupManager::IsValidWeaponID(weaponId))
            {
                model = CClientPickupManager::GetWeaponModel(weaponId);

                const double   ammoValue = ammo.value_or(50.0);
                unsigned short weaponAmmo = static_cast<unsigned short>(ammoValue);
                if (ammoValue > 9999)
                    weaponAmmo = 9999;

                pickup = new CClientPickup(m_pManager, INVALID_ELEMENT_ID, model, position);
                pickup->m_ucWeaponType = weaponId;
                pickup->m_usAmmo = weaponAmmo;
            }
            break;
        }
        case CClientPickup::CUSTOM:
        {
            model = static_cast<unsigned short>(value);
            if (CClientObjectManager::IsValidModel(model))
                pickup = new CClientPickup(m_pManager, INVALID_ELEMENT_ID, model, position);
            break;
        }
        default:
            break;
    }

    if (!pickup)
        return false;

    CResource& resource = lua_getownerresource(luaVM);
    pickup->SetParent(resource.GetResourceDynamicEntity());
    pickup->m_ucType = type;

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(pickup);

    return pickup;
}

auto CLuaPickupDefs::GetPickupType(CClientPickup* pickup) noexcept
{
    return static_cast<std::uint8_t>(pickup->m_ucType);
}

auto CLuaPickupDefs::GetPickupWeapon(CClientPickup* pickup) noexcept
{
    return static_cast<std::uint8_t>(pickup->m_ucWeaponType);
}

auto CLuaPickupDefs::GetPickupAmount(CClientPickup* pickup) noexcept
{
    return pickup->m_fAmount;
}

auto CLuaPickupDefs::GetPickupAmmo(CClientPickup* pickup) noexcept
{
    return static_cast<std::uint16_t>(pickup->m_usAmmo);
}

bool CLuaPickupDefs::SetPickupType(CClientEntity* entity, std::uint8_t type, double value, std::optional<double> ammo)
{
    if (entity->CountChildren() && entity->IsCallPropagationEnabled())
    {
        CElementListSnapshotRef children = entity->GetChildrenListSnapshot();
        for (CElementListSnapshot::const_iterator iter = children->begin(); iter != children->end(); iter++)
            if (!(*iter)->IsBeingDeleted())
                SetPickupType(*iter, type, value, ammo);
    }

    if (!IS_PICKUP(entity))
        return false;

    CClientPickup& pickup = static_cast<CClientPickup&>(*entity);

    if (type == CClientPickup::ARMOR || type == CClientPickup::HEALTH)
    {
        if (value >= 0 && value <= 100)
        {
            pickup.SetModel(type == CClientPickup::ARMOR ? CClientPickupManager::GetArmorModel() : CClientPickupManager::GetHealthModel());
            pickup.m_ucType = type;
            pickup.m_fAmount = static_cast<float>(value);
            return true;
        }
    }
    else if (type == CClientPickup::WEAPON)
    {
        const unsigned char weaponId = static_cast<unsigned char>(value);
        if (CClientPickupManager::IsValidWeaponID(weaponId))
        {
            const double   ammoValue = ammo.value_or(50.0);
            unsigned short weaponAmmo = static_cast<unsigned short>(ammoValue);
            if (ammoValue > 9999)
                weaponAmmo = 9999;

            pickup.SetModel(CClientPickupManager::GetWeaponModel(weaponId));
            pickup.m_ucType = type;
            pickup.m_ucWeaponType = weaponId;
            pickup.m_usAmmo = weaponAmmo;
            return true;
        }
    }
    else if (type == CClientPickup::CUSTOM)
    {
        const unsigned short model = static_cast<unsigned short>(value);
        if (CClientObjectManager::IsValidModel(model))
        {
            pickup.SetModel(model);
            pickup.m_ucType = type;
            return true;
        }
    }

    return false;
}

void CLuaPickupDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"createPickup", ArgumentParserWarn<false, CreatePickup>},

        {"getPickupType", ArgumentParserWarn<false, GetPickupType>},     {"getPickupWeapon", ArgumentParserWarn<false, GetPickupWeapon>},
        {"getPickupAmount", ArgumentParserWarn<false, GetPickupAmount>}, {"getPickupAmmo", ArgumentParserWarn<false, GetPickupAmmo>},

        {"setPickupType", ArgumentParserWarn<false, SetPickupType>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaPickupDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createPickup");
    lua_classfunction(luaVM, "getAmmo", "getPickupAmmo");
    lua_classfunction(luaVM, "getAmount", "getPickupAmount");
    lua_classfunction(luaVM, "getWeapon", "getPickupWeapon");
    lua_classfunction(luaVM, "getType", "getPickupType");
    lua_classfunction(luaVM, "setType", "setPickupType");

    lua_classvariable(luaVM, "ammo", nullptr, "getPickupAmmo");
    lua_classvariable(luaVM, "amount", nullptr, "getPickupAmount");
    lua_classvariable(luaVM, "weapon", nullptr, "getPickupWeapon");
    lua_classvariable(luaVM, "pickupType", "setPickupType", "getPickupType");

    lua_registerclass(luaVM, "Pickup", "Element");
}
