/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaProjectileDefs.cpp
 *  PURPOSE:     Lua definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "lua/CLuaFunctionParser.h"

void CLuaProjectileDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"createProjectile", ArgumentParserWarn<false, CreateProjectile>},         {"getProjectileType", ArgumentParserWarn<false, GetProjectileType>},
        {"getProjectileTarget", ArgumentParserWarn<false, GetProjectileTarget>},   {"getProjectileCreator", ArgumentParserWarn<false, GetProjectileCreator>},
        {"getProjectileForce", ArgumentParserWarn<false, GetProjectileForce>},     {"setProjectileCounter", ArgumentParserWarn<false, SetProjectileCounter>},
        {"getProjectileCounter", ArgumentParserWarn<false, GetProjectileCounter>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaProjectileDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createProjectile");
    lua_classfunction(luaVM, "getCreator", "getProjectileCreator");
    lua_classfunction(luaVM, "getForce", "getProjectileForce");
    lua_classfunction(luaVM, "getTarget", "getProjectileTarget");
    lua_classfunction(luaVM, "getType", "getProjectileType");
    lua_classfunction(luaVM, "getCounter", "getProjectileCounter");
    lua_classfunction(luaVM, "setCounter", "setProjectileCounter");

    lua_classvariable(luaVM, "creator", nullptr, "getProjectileCreator");
    lua_classvariable(luaVM, "force", nullptr, "getProjectileForce");
    lua_classvariable(luaVM, "target", nullptr, "getProjectileTarget");
    lua_classvariable(luaVM, "type", nullptr, "getProjectileType");
    lua_classvariable(luaVM, "counter", "setProjectileCounter", "getProjectileCounter");

    lua_registerclass(luaVM, "Projectile", "Element");
}

std::variant<CClientProjectile*, bool> CLuaProjectileDefs::CreateProjectile(lua_State* luaVM, CClientEntity* creator, std::uint8_t weaponType,
                                                                            std::optional<CVector> origin, std::optional<float> force,
                                                                            std::optional<std::variant<CClientEntity*, bool>> target,
                                                                            std::optional<CVector> rotation, std::optional<CVector> velocity,
                                                                            std::optional<std::uint16_t> model)
{
    CResource& resource = lua_getownerresource(luaVM);

    CClientEntity* targetEntity = nullptr;
    if (target.has_value())
    {
        if (auto* targetBool = std::get_if<bool>(&*target))
        {
            if (*targetBool)
                throw std::invalid_argument("Expected element at argument 5");
        }
        else
            targetEntity = std::get<CClientEntity*>(*target);
    }

    CVector vecOrigin = origin.value_or(CVector());
    if (!origin.has_value())
        creator->GetPosition(vecOrigin);

    CVector vecRotation = rotation.value_or(CVector());
    CVector vecVelocity = velocity.value_or(CVector());
    ConvertDegreesToRadians(vecRotation);

    const std::uint16_t modelId = model.value_or(0);
    const eWeaponType   weapon = static_cast<eWeaponType>(weaponType);

    // Valid creator type?
    switch (creator->GetType())
    {
        case CCLIENTPED:
        case CCLIENTPLAYER:
        case CCLIENTVEHICLE:
        {
            // Valid weapon type?
            switch (weapon)
            {
                case WEAPONTYPE_GRENADE:
                case WEAPONTYPE_TEARGAS:
                case WEAPONTYPE_MOLOTOV:
                case WEAPONTYPE_ROCKET:
                case WEAPONTYPE_ROCKET_HS:
                case WEAPONTYPE_FREEFALL_BOMB:
                case WEAPONTYPE_REMOTE_SATCHEL_CHARGE:
                case WEAPONTYPE_FLARE:
                {
                    // Valid model ID? (0 means projectile will use default model)
                    if (modelId == 0 || CClientObjectManager::IsValidModel(modelId))
                    {
                        CClientProjectile* projectile =
                            m_pManager->GetProjectileManager()->Create(creator, weapon, vecOrigin, force.value_or(1.0f), nullptr, targetEntity);
                        if (projectile)
                        {
                            // Set our initiation data, which will be used on the next frame
                            projectile->Initiate(vecOrigin, vecRotation, vecVelocity, modelId);
                            projectile->SetParent(resource.GetResourceDynamicEntity());

                            if (CElementGroup* elementGroup = resource.GetElementGroup())
                                elementGroup->Add(projectile);

                            return projectile;
                        }
                    }
                    break;
                }
                default:
                    break;
            }

            break;
        }
        default:
            break;
    }

    return false;
}

std::uint8_t CLuaProjectileDefs::GetProjectileType(CClientProjectile* projectile) noexcept
{
    return static_cast<std::uint8_t>(projectile->GetWeaponType());
}

std::variant<CClientEntity*, bool> CLuaProjectileDefs::GetProjectileTarget(CClientProjectile* projectile)
{
    const auto weapon = projectile->GetWeaponType();
    if (weapon == WEAPONTYPE_ROCKET_HS)
        return projectile->GetTargetEntity();

    if (weapon == WEAPONTYPE_REMOTE_SATCHEL_CHARGE)
        return projectile->GetSatchelAttachedTo();

    return false;
}

CClientEntity* CLuaProjectileDefs::GetProjectileCreator(CClientProjectile* projectile) noexcept
{
    return projectile->GetCreator();
}

float CLuaProjectileDefs::GetProjectileForce(CClientProjectile* projectile) noexcept
{
    return projectile->GetForce();
}

std::uint32_t CLuaProjectileDefs::GetProjectileCounter(CClientProjectile* projectile) noexcept
{
    return static_cast<std::uint32_t>(projectile->GetCounter());
}

bool CLuaProjectileDefs::SetProjectileCounter(CClientProjectile* projectile, std::uint32_t counter)
{
    projectile->SetCounter(counter);
    return true;
}
