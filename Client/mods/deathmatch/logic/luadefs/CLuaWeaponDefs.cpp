/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/shared_logic/luadefs/CLuaWeaponDefs.cpp
 *  PURPOSE:     Lua definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "game/CWeaponStatManager.h"
#include "lua/CLuaFunctionParser.h"

#define MIN_CLIENT_REQ_WEAPON_PROPERTY_FLAG "1.3.5-9.06139"

static eWeaponType ParseWeaponType(const std::variant<int, std::string>& weaponType)
{
    eWeaponType type = eWeaponType::WEAPONTYPE_INVALID;
    if (std::holds_alternative<int>(weaponType))
        type = static_cast<eWeaponType>(std::get<int>(weaponType));
    else
        StringToEnum(std::get<std::string>(weaponType), type);

    if (type < eWeaponType::WEAPONTYPE_UNARMED || type > eWeaponType::WEAPONTYPE_FLARE)
        throw LuaFunctionError("Weapon ID or name is invalid.", true);

    return type;
}

void CLuaWeaponDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"getWeaponNameFromID", ArgumentParserWarn<false, GetWeaponNameFromID>},
        {"getWeaponIDFromName", ArgumentParserWarn<false, GetWeaponIDFromName>},
        {"getSlotFromWeapon", ArgumentParserWarn<false, GetSlotFromWeapon>},
        {"createWeapon", ArgumentParserWarn<false, CreateWeapon>},
        {"setWeaponProperty", ArgumentParserWarn<false, SetWeaponProperty>},
        {"getWeaponProperty", ArgumentParserWarn<false, GetWeaponProperty>},
        {"getOriginalWeaponProperty", ArgumentParserWarn<false, GetOriginalWeaponProperty>},
        {"fireWeapon", ArgumentParserWarn<false, FireWeapon>},
        {"setWeaponState", ArgumentParserWarn<false, SetWeaponState>},
        {"getWeaponState", ArgumentParserWarn<false, GetWeaponState>},
        {"setWeaponTarget", ArgumentParserWarn<false, SetWeaponTarget>},
        {"getWeaponTarget", ArgumentParserWarn<false, GetWeaponTarget>},
        // {"setWeaponOwner", SetWeaponOwner},
        {"getWeaponOwner", ArgumentParserWarn<false, GetWeaponOwner>},
        {"setWeaponFlags", ArgumentParserWarn<false, SetWeaponFlags>},
        {"getWeaponFlags", ArgumentParserWarn<false, GetWeaponFlags>},
        {"setWeaponFiringRate", ArgumentParserWarn<false, SetWeaponFiringRate>},
        {"getWeaponFiringRate", ArgumentParserWarn<false, GetWeaponFiringRate>},
        {"resetWeaponFiringRate", ArgumentParserWarn<false, ResetWeaponFiringRate>},
        {"getWeaponAmmo", ArgumentParserWarn<false, GetWeaponAmmo>},
        {"getWeaponClipAmmo", ArgumentParserWarn<false, GetWeaponClipAmmo>},
        {"setWeaponAmmo", ArgumentParserWarn<false, SetWeaponAmmo>},
        {"setWeaponClipAmmo", ArgumentParserWarn<false, SetWeaponClipAmmo>},
        {"setWeaponRenderEnabled", ArgumentParser<SetWeaponRenderEnabled>},
        {"isWeaponRenderEnabled", ArgumentParser<IsWeaponRenderEnabled>}};

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaWeaponDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "create", "createWeapon");
    lua_classfunction(luaVM, "fire", "fireWeapon");
    lua_classfunction(luaVM, "resetFiringRate", "resetWeaponFiringRate");

    lua_classfunction(luaVM, "setProperty", "setWeaponProperty");
    lua_classfunction(luaVM, "setTarget", "setWeaponTarget");
    lua_classfunction(luaVM, "setFiringRate", "setWeaponFiringRate");
    lua_classfunction(luaVM, "setState", "setWeaponState");
    lua_classfunction(luaVM, "setFlags", "setWeaponFlags");
    lua_classfunction(luaVM, "setAmmo", "setWeaponAmmo");
    lua_classfunction(luaVM, "setClipAmmo", "setWeaponClipAmmo");

    lua_classfunction(luaVM, "getProperty", "getWeaponProperty");
    lua_classfunction(luaVM, "getOwner", "getWeaponOwner");
    lua_classfunction(luaVM, "getTarget", "getWeaponTarget");
    lua_classfunction(luaVM, "getFiringRate", "getWeaponFiringRate");
    lua_classfunction(luaVM, "getState", "getWeaponState");
    lua_classfunction(luaVM, "getFlags", "getWeaponFlags");
    lua_classfunction(luaVM, "getAmmo", "getWeaponAmmo");
    lua_classfunction(luaVM, "getClipAmmo", "getWeaponClipAmmo");

    lua_classvariable(luaVM, "target", nullptr, "getWeaponTarget");
    lua_classvariable(luaVM, "firingRate", "setWeaponFiringRate", "getWeaponFiringRate");
    lua_classvariable(luaVM, "state", "setWeaponState", "getWeaponState");
    lua_classvariable(luaVM, "ammo", "setWeaponAmmo", "getWeaponAmmo");
    lua_classvariable(luaVM, "clipAmmo", "setWeaponClipAmmo", "getWeaponClipAmmo");

    lua_registerclass(luaVM, "Weapon", "Element");
}

std::variant<std::string, bool> CLuaWeaponDefs::GetWeaponNameFromID(std::uint8_t weaponID)
{
    if (weaponID <= 59)
    {
        const char* name = CWeaponNames::GetWeaponName(weaponID);
        if (name && *name)
            return std::string(name);
    }

    return false;
}

std::variant<std::uint8_t, bool> CLuaWeaponDefs::GetWeaponIDFromName(std::string name)
{
    const unsigned char weaponID = CWeaponNames::GetWeaponID(name.c_str());
    if (weaponID != 0xFF)
        return weaponID;

    return false;
}

std::variant<int, bool> CLuaWeaponDefs::GetSlotFromWeapon(std::variant<int, std::string> weaponType)
{
    const eWeaponType type = ParseWeaponType(weaponType);
    const char        slot = CWeaponNames::GetSlotFromWeapon(type);
    if (slot >= 0)
        return static_cast<int>(slot);

    return false;
}

std::variant<CClientWeapon*, bool> CLuaWeaponDefs::CreateWeapon(lua_State* luaVM, std::variant<int, std::string> weaponType, CVector position)
{
    const eWeaponType type = ParseWeaponType(weaponType);
    CResource&        resource = lua_getownerresource(luaVM);

    CClientWeapon* weapon = new CClientWeapon(m_pManager, INVALID_ELEMENT_ID, type);
    weapon->SetPosition(position);
    weapon->SetParent(resource.GetResourceDynamicEntity());

    if (CElementGroup* elementGroup = resource.GetElementGroup())
        elementGroup->Add(weapon);

    return weapon;
}

bool CLuaWeaponDefs::SetWeaponProperty(CClientWeapon* weapon, WeaponProperty::Enum weaponProperty, std::variant<CVector, float> value)
{
    if (weaponProperty == WeaponProperty::WEAPON_DAMAGE)
    {
        if (!std::holds_alternative<float>(value))
            throw std::invalid_argument("Expected number at argument 3");

        weapon->GetWeaponStat()->SetDamagePerHit(static_cast<short>(std::get<float>(value)));
        return true;
    }

    if (weaponProperty == WeaponProperty::WEAPON_FIRE_ROTATION)
    {
        if (!std::holds_alternative<CVector>(value))
            throw std::invalid_argument("Expected vector3 at argument 3");

        CVector vecRotationRadians = std::get<CVector>(value);
        ConvertDegreesToRadians(vecRotationRadians);
        weapon->SetFireRotationNoTarget(vecRotationRadians);
        return true;
    }

    if (!std::holds_alternative<float>(value))
        throw std::invalid_argument("Expected number at argument 3");

    const float fData = std::get<float>(value);
    if (weaponProperty == WeaponProperty::WEAPON_ACCURACY)
    {
        weapon->GetWeaponStat()->SetAccuracy(fData);
        return true;
    }
    if (weaponProperty == WeaponProperty::WEAPON_TARGET_RANGE)
    {
        weapon->GetWeaponStat()->SetTargetRange(fData);
        return true;
    }
    if (weaponProperty == WeaponProperty::WEAPON_WEAPON_RANGE)
    {
        weapon->GetWeaponStat()->SetWeaponRange(fData);
        return true;
    }

    return false;
}

bool CLuaWeaponDefs::FireWeapon(CClientWeapon* weapon)
{
    weapon->Fire();
    return true;
}

bool CLuaWeaponDefs::SetWeaponState(CClientWeapon* weapon, eWeaponState weaponState)
{
    weapon->SetWeaponState(weaponState);
    return true;
}

std::string CLuaWeaponDefs::GetWeaponState(CClientWeapon* weapon)
{
    return std::string(EnumToString(weapon->GetWeaponState()));
}

bool CLuaWeaponDefs::SetWeaponTarget(CClientWeapon* weapon, std::variant<CClientEntity*, CVector, CLuaArgument> target, std::optional<std::int32_t> targetBone)
{
    if (auto* entityTarget = std::get_if<CClientEntity*>(&target))
    {
        weapon->SetWeaponTarget(*entityTarget, targetBone.value_or(255));
        return true;
    }

    if (auto* vectorTarget = std::get_if<CVector>(&target))
    {
        weapon->SetWeaponTarget(*vectorTarget);
        return true;
    }

    const CLuaArgument& argument = std::get<CLuaArgument>(target);
    if (argument.GetType() != LUA_TNIL)
        throw std::invalid_argument("Expected element, number or nil at argument 2");

    weapon->ResetWeaponTarget();
    return true;
}

std::variant<CLuaMultiReturn<float, float, float>, CClientEntity*> CLuaWeaponDefs::GetWeaponTarget(CClientWeapon* weapon)
{
    switch (weapon->GetWeaponTargetType())
    {
        case TARGET_TYPE_VECTOR:
        {
            CVector vecTarget = weapon->GetWeaponVectorTarget();
            return CLuaMultiReturn<float, float, float>{vecTarget.fX, vecTarget.fY, vecTarget.fZ};
        }
        case TARGET_TYPE_ENTITY:
            return weapon->GetWeaponEntityTarget();
        case TARGET_TYPE_FIXED:
            return static_cast<CClientEntity*>(nullptr);
    }

    return static_cast<CClientEntity*>(nullptr);
}

std::variant<CClientEntity*, bool> CLuaWeaponDefs::GetWeaponOwner(CClientWeapon* weapon)
{
    CClientPlayer* pOwner = weapon->GetOwner();
    if (pOwner)
        return static_cast<CClientEntity*>(pOwner);

    return false;
}

bool CLuaWeaponDefs::SetWeaponOwner(CClientWeapon* weapon, std::optional<CClientPlayer*> player)
{
    weapon->SetOwner(player.value_or(nullptr));
    return true;
}

bool CLuaWeaponDefs::SetWeaponFlags(CClientWeapon* weapon, eWeaponFlags flag, bool flagValue, std::optional<bool> checkCarTires,
                                    std::optional<bool> checkDummies, std::optional<bool> checkObjects, std::optional<bool> checkPeds,
                                    std::optional<bool> checkVehicles, std::optional<bool> seeThroughStuff, std::optional<bool> shootThroughStuff)
{
    if (flag != WEAPONFLAGS_FLAGS)
        return weapon->SetFlags(flag, flagValue);

    if (!checkCarTires || !checkDummies || !checkObjects || !checkPeds || !checkVehicles || !seeThroughStuff || !shootThroughStuff)
        throw std::invalid_argument("Expected boolean");

    SLineOfSightFlags flags;
    flags.bCheckBuildings = flagValue;
    flags.bCheckCarTires = *checkCarTires;
    flags.bCheckDummies = *checkDummies;
    flags.bCheckObjects = *checkObjects;
    flags.bCheckPeds = *checkPeds;
    flags.bCheckVehicles = *checkVehicles;
    flags.bSeeThroughStuff = *seeThroughStuff;
    flags.bShootThroughStuff = *shootThroughStuff;
    return weapon->SetFlags(flags);
}

std::variant<bool, CLuaMultiReturn<bool, bool, bool, bool, bool, bool, bool, bool>> CLuaWeaponDefs::GetWeaponFlags(CClientWeapon* weapon, eWeaponFlags flag)
{
    if (flag != WEAPONFLAGS_FLAGS)
    {
        bool bData = false;
        return weapon->GetFlags(flag, bData) ? bData : false;
    }

    SLineOfSightFlags flags;
    if (!weapon->GetFlags(flags))
        return false;

    return CLuaMultiReturn<bool, bool, bool, bool, bool, bool, bool, bool>{flags.bCheckBuildings,  flags.bCheckCarTires,    flags.bCheckDummies,
                                                                           flags.bCheckObjects,    flags.bCheckPeds,        flags.bCheckVehicles,
                                                                           flags.bSeeThroughStuff, flags.bShootThroughStuff};
}

bool CLuaWeaponDefs::SetWeaponFiringRate(CClientWeapon* weapon, std::int32_t firingRate)
{
    weapon->SetWeaponFireTime(firingRate);
    return true;
}

int CLuaWeaponDefs::GetWeaponFiringRate(CClientWeapon* weapon)
{
    return weapon->GetWeaponFireTime();
}

bool CLuaWeaponDefs::ResetWeaponFiringRate(CClientWeapon* weapon)
{
    weapon->ResetWeaponFireTime();
    return true;
}

int CLuaWeaponDefs::GetWeaponAmmo(CClientWeapon* weapon)
{
    return weapon->GetAmmo();
}

int CLuaWeaponDefs::GetWeaponClipAmmo(CClientWeapon* weapon)
{
    return weapon->GetClipAmmo();
}

bool CLuaWeaponDefs::SetWeaponAmmo(CClientWeapon* weapon, std::int32_t ammo)
{
    weapon->SetAmmo(ammo);
    return true;
}

bool CLuaWeaponDefs::SetWeaponClipAmmo(CClientWeapon* weapon, std::int32_t clipAmmo)
{
    weapon->SetClipAmmo(clipAmmo);
    return true;
}

std::variant<float, int, bool, CLuaMultiReturn<float, float, float>> CLuaWeaponDefs::GetWeaponProperty(lua_State*                                     luaVM,
                                                                                                       std::variant<CClientWeapon*, int, std::string> weapon,
                                                                                                       std::variant<int, std::string> weaponSkill,
                                                                                                       WeaponProperty::Enum           property)
{
    eWeaponSkill skill = WEAPONSKILL_POOR;
    if (std::holds_alternative<int>(weaponSkill))
        skill = static_cast<eWeaponSkill>(std::get<int>(weaponSkill));
    else if (std::holds_alternative<std::string>(weaponSkill))
        StringToEnum(std::get<std::string>(weaponSkill), skill);

    if (skill < eWeaponSkill::WEAPONSKILL_POOR || skill >= eWeaponSkill::WEAPONSKILL_MAX_NUMBER)
        throw LuaFunctionError("Invalid weapon skill value.", true);

    // custom weapon
    if (std::holds_alternative<CClientWeapon*>(weapon))
    {
        auto*        weaponPtr = std::get<CClientWeapon*>(weapon);
        CWeaponStat* weaponStats = weaponPtr->GetWeaponStat();
        if (!weaponPtr || !weaponStats)
            return false;

        switch (property)
        {
            case WeaponProperty::WEAPON_DAMAGE:
                return weaponStats->GetDamagePerHit();
            case WeaponProperty::WEAPON_FIRE_ROTATION:
            {
                CVector fireRotation = weaponPtr->GetFireRotationNoTarget();
                ConvertRadiansToDegrees(fireRotation);

                return CLuaMultiReturn<float, float, float>(fireRotation.fX, fireRotation.fY, fireRotation.fZ);
            }
            case WeaponProperty::WEAPON_ACCURACY:
                return weaponStats->GetAccuracy();
            case WeaponProperty::WEAPON_TARGET_RANGE:
                return weaponStats->GetTargetRange();
            case WeaponProperty::WEAPON_WEAPON_RANGE:
                return weaponStats->GetWeaponRange();
            default:
                return false;
        }
    }

    eWeaponType weaponType = eWeaponType::WEAPONTYPE_INVALID;
    if (std::holds_alternative<int>(weapon))
        weaponType = static_cast<eWeaponType>(std::get<int>(weapon));
    else if (std::holds_alternative<std::string>(weapon))
        StringToEnum(std::get<std::string>(weapon), weaponType);

    if (weaponType < eWeaponType::WEAPONTYPE_UNARMED || weaponType > eWeaponType::WEAPONTYPE_FLARE)
        throw LuaFunctionError("Weapon ID or name is invalid.", true);

    CWeaponStat* weaponStats = g_pGame->GetWeaponStatManager()->GetWeaponStats(weaponType, skill);
    if (!weaponStats)
        return false;

    switch (property)
    {
        case WeaponProperty::WEAPON_WEAPON_RANGE:
            return weaponStats->GetWeaponRange();
        case WeaponProperty::WEAPON_TARGET_RANGE:
            return weaponStats->GetTargetRange();
        case WeaponProperty::WEAPON_ACCURACY:
            return weaponStats->GetAccuracy();
        case WeaponProperty::WEAPON_FIRING_SPEED:
            return weaponStats->GetFiringSpeed();
        case WeaponProperty::WEAPON_LIFE_SPAN:
            return weaponStats->GetLifeSpan();
        case WeaponProperty::WEAPON_SPREAD:
            return weaponStats->GetSpread();
        case WeaponProperty::WEAPON_MOVE_SPEED:
            return weaponStats->GetMoveSpeed();
        case WeaponProperty::WEAPON_REQ_SKILL_LEVEL:
            return weaponStats->GetRequiredStatLevel();
        case WeaponProperty::WEAPON_ANIM_LOOP_START:
            return weaponStats->GetWeaponAnimLoopStart();
        case WeaponProperty::WEAPON_ANIM_LOOP_STOP:
            return weaponStats->GetWeaponAnimLoopStop();
        case WeaponProperty::WEAPON_ANIM_LOOP_RELEASE_BULLET_TIME:
            return weaponStats->GetWeaponAnimLoopFireTime();
        case WeaponProperty::WEAPON_ANIM2_LOOP_START:
            return weaponStats->GetWeaponAnim2LoopStart();
        case WeaponProperty::WEAPON_ANIM2_LOOP_STOP:
            return weaponStats->GetWeaponAnim2LoopStop();
        case WeaponProperty::WEAPON_ANIM2_LOOP_RELEASE_BULLET_TIME:
            return weaponStats->GetWeaponAnim2LoopFireTime();
        case WeaponProperty::WEAPON_ANIM_BREAKOUT_TIME:
            return weaponStats->GetWeaponAnimBreakoutTime();
        case WeaponProperty::WEAPON_RADIUS:
            return weaponStats->GetRadius();
        case WeaponProperty::WEAPON_DAMAGE:
            return weaponStats->GetDamagePerHit();
        case WeaponProperty::WEAPON_MAX_CLIP_AMMO:
            return weaponStats->GetMaximumClipAmmo();
        case WeaponProperty::WEAPON_FLAGS:
            return weaponStats->GetFlags();
        case WeaponProperty::WEAPON_ANIM_GROUP:
            return static_cast<int>(weaponStats->GetAnimGroup());
        case WeaponProperty::WEAPON_FIRETYPE:
            return weaponStats->GetFireType();
        case WeaponProperty::WEAPON_MODEL:
            return weaponStats->GetModel();
        case WeaponProperty::WEAPON_MODEL2:
            return weaponStats->GetModel2();
        case WeaponProperty::WEAPON_SLOT:
            return weaponStats->GetSlot();
        case WeaponProperty::WEAPON_AIM_OFFSET:
            return weaponStats->GetAimOffsetIndex();
        case WeaponProperty::WEAPON_SKILL_LEVEL:
            return weaponStats->GetSkill();
        case WeaponProperty::WEAPON_DEFAULT_COMBO:
            return weaponStats->GetDefaultCombo();
        case WeaponProperty::WEAPON_COMBOS_AVAILABLE:
            return weaponStats->GetCombosAvailable();
        case WeaponProperty::WEAPON_FIRE_OFFSET:
        {
            CVector* fireOffset = weaponStats->GetFireOffset();
            return CLuaMultiReturn<float, float, float>(fireOffset->fX, fireOffset->fY, fireOffset->fZ);
        }
        case WeaponProperty::WEAPON_FLAG_AIM_NO_AUTO:
        case WeaponProperty::WEAPON_FLAG_AIM_ARM:
        case WeaponProperty::WEAPON_FLAG_AIM_1ST_PERSON:
        case WeaponProperty::WEAPON_FLAG_AIM_FREE:
        case WeaponProperty::WEAPON_FLAG_MOVE_AND_AIM:
        case WeaponProperty::WEAPON_FLAG_MOVE_AND_SHOOT:
        case WeaponProperty::WEAPON_FLAG_TYPE_THROW:
        case WeaponProperty::WEAPON_FLAG_TYPE_HEAVY:
        case WeaponProperty::WEAPON_FLAG_TYPE_CONSTANT:
        case WeaponProperty::WEAPON_FLAG_TYPE_DUAL:
        case WeaponProperty::WEAPON_FLAG_ANIM_RELOAD:
        case WeaponProperty::WEAPON_FLAG_ANIM_CROUCH:
        case WeaponProperty::WEAPON_FLAG_ANIM_RELOAD_LOOP:
        case WeaponProperty::WEAPON_FLAG_ANIM_RELOAD_LONG:
        case WeaponProperty::WEAPON_FLAG_SHOT_SLOWS:
        case WeaponProperty::WEAPON_FLAG_SHOT_RAND_SPEED:
        case WeaponProperty::WEAPON_FLAG_SHOT_ANIM_ABRUPT:
        case WeaponProperty::WEAPON_FLAG_SHOT_EXPANDS:
        {
            MinClientReqCheck(luaVM, MIN_CLIENT_REQ_WEAPON_PROPERTY_FLAG, "flag name is being used");
            return weaponStats->IsFlagSet(GetWeaponPropertyFlagBit(property));
        }
        default:
            throw LuaFunctionError("Unsupported weapon property at argument 3", true);
    }

    return false;
}

std::variant<float, int, bool, CLuaMultiReturn<float, float, float>> CLuaWeaponDefs::GetOriginalWeaponProperty(lua_State*                     luaVM,
                                                                                                               std::variant<int, std::string> weapon,
                                                                                                               std::variant<int, std::string> weaponSkill,
                                                                                                               WeaponProperty::Enum           property)
{
    eWeaponType weaponType = eWeaponType::WEAPONTYPE_INVALID;
    if (std::holds_alternative<int>(weapon))
        weaponType = static_cast<eWeaponType>(std::get<int>(weapon));
    else if (std::holds_alternative<std::string>(weapon))
        StringToEnum(std::get<std::string>(weapon), weaponType);

    if (weaponType < eWeaponType::WEAPONTYPE_UNARMED || weaponType > eWeaponType::WEAPONTYPE_FLARE)
        throw LuaFunctionError("Weapon ID or name is invalid.", true);

    eWeaponSkill skill = WEAPONSKILL_POOR;
    if (std::holds_alternative<int>(weaponSkill))
        skill = static_cast<eWeaponSkill>(std::get<int>(weaponSkill));
    else if (std::holds_alternative<std::string>(weaponSkill))
        StringToEnum(std::get<std::string>(weaponSkill), skill);

    if (skill < eWeaponSkill::WEAPONSKILL_POOR || skill >= eWeaponSkill::WEAPONSKILL_MAX_NUMBER)
        throw LuaFunctionError("Invalid weapon skill value.", true);

    CWeaponStat* weaponStats = g_pGame->GetWeaponStatManager()->GetOriginalWeaponStats(weaponType, skill);
    if (!weaponStats)
        return false;

    switch (property)
    {
        case WeaponProperty::WEAPON_WEAPON_RANGE:
            return weaponStats->GetWeaponRange();
        case WeaponProperty::WEAPON_TARGET_RANGE:
            return weaponStats->GetTargetRange();
        case WeaponProperty::WEAPON_ACCURACY:
            return weaponStats->GetAccuracy();
        case WeaponProperty::WEAPON_FIRING_SPEED:
            return weaponStats->GetFiringSpeed();
        case WeaponProperty::WEAPON_LIFE_SPAN:
            return weaponStats->GetLifeSpan();
        case WeaponProperty::WEAPON_SPREAD:
            return weaponStats->GetSpread();
        case WeaponProperty::WEAPON_MOVE_SPEED:
            return weaponStats->GetMoveSpeed();
        case WeaponProperty::WEAPON_REQ_SKILL_LEVEL:
            return weaponStats->GetRequiredStatLevel();
        case WeaponProperty::WEAPON_ANIM_LOOP_START:
            return weaponStats->GetWeaponAnimLoopStart();
        case WeaponProperty::WEAPON_ANIM_LOOP_STOP:
            return weaponStats->GetWeaponAnimLoopStop();
        case WeaponProperty::WEAPON_ANIM_LOOP_RELEASE_BULLET_TIME:
            return weaponStats->GetWeaponAnimLoopFireTime();
        case WeaponProperty::WEAPON_ANIM2_LOOP_START:
            return weaponStats->GetWeaponAnim2LoopStart();
        case WeaponProperty::WEAPON_ANIM2_LOOP_STOP:
            return weaponStats->GetWeaponAnim2LoopStop();
        case WeaponProperty::WEAPON_ANIM2_LOOP_RELEASE_BULLET_TIME:
            return weaponStats->GetWeaponAnim2LoopFireTime();
        case WeaponProperty::WEAPON_ANIM_BREAKOUT_TIME:
            return weaponStats->GetWeaponAnimBreakoutTime();
        case WeaponProperty::WEAPON_RADIUS:
            return weaponStats->GetRadius();
        case WeaponProperty::WEAPON_DAMAGE:
            return weaponStats->GetDamagePerHit();
        case WeaponProperty::WEAPON_MAX_CLIP_AMMO:
            return weaponStats->GetMaximumClipAmmo();
        case WeaponProperty::WEAPON_FLAGS:
            return weaponStats->GetFlags();
        case WeaponProperty::WEAPON_ANIM_GROUP:
            return static_cast<int>(weaponStats->GetAnimGroup());
        case WeaponProperty::WEAPON_FIRETYPE:
            return weaponStats->GetFireType();
        case WeaponProperty::WEAPON_MODEL:
            return weaponStats->GetModel();
        case WeaponProperty::WEAPON_MODEL2:
            return weaponStats->GetModel2();
        case WeaponProperty::WEAPON_SLOT:
            return weaponStats->GetSlot();
        case WeaponProperty::WEAPON_AIM_OFFSET:
            return weaponStats->GetAimOffsetIndex();
        case WeaponProperty::WEAPON_SKILL_LEVEL:
            return weaponStats->GetSkill();
        case WeaponProperty::WEAPON_DEFAULT_COMBO:
            return weaponStats->GetDefaultCombo();
        case WeaponProperty::WEAPON_COMBOS_AVAILABLE:
            return weaponStats->GetCombosAvailable();
        case WeaponProperty::WEAPON_FIRE_OFFSET:
        {
            CVector* fireOffset = weaponStats->GetFireOffset();
            return CLuaMultiReturn<float, float, float>(fireOffset->fX, fireOffset->fY, fireOffset->fZ);
        }
        case WeaponProperty::WEAPON_FLAG_AIM_NO_AUTO:
        case WeaponProperty::WEAPON_FLAG_AIM_ARM:
        case WeaponProperty::WEAPON_FLAG_AIM_1ST_PERSON:
        case WeaponProperty::WEAPON_FLAG_AIM_FREE:
        case WeaponProperty::WEAPON_FLAG_MOVE_AND_AIM:
        case WeaponProperty::WEAPON_FLAG_MOVE_AND_SHOOT:
        case WeaponProperty::WEAPON_FLAG_TYPE_THROW:
        case WeaponProperty::WEAPON_FLAG_TYPE_HEAVY:
        case WeaponProperty::WEAPON_FLAG_TYPE_CONSTANT:
        case WeaponProperty::WEAPON_FLAG_TYPE_DUAL:
        case WeaponProperty::WEAPON_FLAG_ANIM_RELOAD:
        case WeaponProperty::WEAPON_FLAG_ANIM_CROUCH:
        case WeaponProperty::WEAPON_FLAG_ANIM_RELOAD_LOOP:
        case WeaponProperty::WEAPON_FLAG_ANIM_RELOAD_LONG:
        case WeaponProperty::WEAPON_FLAG_SHOT_SLOWS:
        case WeaponProperty::WEAPON_FLAG_SHOT_RAND_SPEED:
        case WeaponProperty::WEAPON_FLAG_SHOT_ANIM_ABRUPT:
        case WeaponProperty::WEAPON_FLAG_SHOT_EXPANDS:
        {
            MinClientReqCheck(luaVM, MIN_CLIENT_REQ_WEAPON_PROPERTY_FLAG, "flag name is being used");
            return weaponStats->IsFlagSet(GetWeaponPropertyFlagBit(property));
        }
        default:
            throw LuaFunctionError("Unsupported weapon property at argument 3", true);
    }

    return false;
}

bool CLuaWeaponDefs::SetWeaponRenderEnabled(bool enabled)
{
    g_pClientGame->SetWeaponRenderEnabled(enabled);
    return true;
}

bool CLuaWeaponDefs::IsWeaponRenderEnabled()
{
    return g_pClientGame->IsWeaponRenderEnabled();
}
