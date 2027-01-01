/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.x
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaACLDefs.cpp
 *  PURPOSE:     Lua ACL function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaACLDefs.h"
#include "CGame.h"
#include "Utils.h"
#include "lua/CLuaFunctionParser.h"

// Helper function
static const char* GetResourceName(lua_State* luaVM)
{
    CLuaMain* luaMain = g_pGame->GetLuaManager()->GetVirtualMachine(luaVM);
    return luaMain ? luaMain->GetScriptName() : "";
}

void CLuaACLDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"aclReload", ArgumentParserWarn<false, ACLReload>},
        {"aclSave", ArgumentParserWarn<false, ACLSave>},

        {"aclCreate", ArgumentParserWarn<false, ACLCreate>},
        {"aclDestroy", ArgumentParserWarn<false, ACLDestroy>},

        {"aclGet", ArgumentParserWarn<false, ACLGet>},

        {"aclList", ArgumentParserWarn<false, ACLList>},
        {"aclGetName", ArgumentParserWarn<false, ACLGetName>},

        {"aclGetRight", ArgumentParserWarn<false, ACLGetRight>},
        {"aclSetRight", ArgumentParserWarn<false, ACLSetRight>},
        {"aclListRights", ArgumentParserWarn<false, ACLListRights>},
        {"aclRemoveRight", ArgumentParserWarn<false, ACLRemoveRight>},

        {"aclCreateGroup", ArgumentParserWarn<false, ACLCreateGroup>},
        {"aclDestroyGroup", ArgumentParserWarn<false, ACLDestroyGroup>},

        {"aclGetGroup", ArgumentParserWarn<false, ACLGetGroup>},
        {"aclGroupList", ArgumentParserWarn<false, ACLGroupList>},

        {"aclGroupGetName", ArgumentParserWarn<false, ACLGroupGetName>},
        {"aclGroupAddACL", ArgumentParserWarn<false, ACLGroupAddACL>},
        {"aclGroupListACL", ArgumentParserWarn<false, ACLGroupListACL>},
        {"aclGroupRemoveACL", ArgumentParserWarn<false, ACLGroupRemoveACL>},
        {"aclGroupAddObject", ArgumentParserWarn<false, ACLGroupAddObject>},
        {"aclGroupListObjects", ArgumentParserWarn<false, ACLGroupListObjects>},
        {"aclGroupRemoveObject", ArgumentParserWarn<false, ACLGroupRemoveObject>},

        {"isObjectInACLGroup", ArgumentParserWarn<false, IsObjectInACLGroup>},
        {"hasObjectPermissionTo", ArgumentParserWarn<nullptr, HasObjectPermissionTo>},
        {"aclObjectGetGroups", ArgumentParser<ACLObjectGetGroups>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaACLDefs::AddClass(lua_State* luaVM)
{
    // ACL class
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "save", "aclSave");
    lua_classfunction(luaVM, "get", "aclGet");
    lua_classfunction(luaVM, "reload", "aclReload");
    lua_classfunction(luaVM, "list", "aclList");
    lua_classfunction(luaVM, "hasObjectPermissionTo", "hasObjectPermissionTo");
    lua_classfunction(luaVM, "aclObjectGetGroups", "aclObjectGetGroups");

    lua_classfunction(luaVM, "create", "aclCreate");
    lua_classfunction(luaVM, "destroy", "aclDestroy");
    lua_classfunction(luaVM, "listRights", "aclListRights");
    lua_classfunction(luaVM, "removeRight", "aclRemoveRight");

    lua_classfunction(luaVM, "getName", "aclGetName");
    lua_classfunction(luaVM, "getRight", "aclGetRight");

    lua_classfunction(luaVM, "setRight", "aclSetRight");

    lua_classvariable(luaVM, "name", nullptr, "aclGetName");

    lua_registerclass(luaVM, "ACL");

    // ACLGroup class
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "get", "aclGetGroup");
    lua_classfunction(luaVM, "list", "aclGroupList");

    lua_classfunction(luaVM, "create", "aclCreateGroup");
    lua_classfunction(luaVM, "destroy", "aclDestroyGroup");
    lua_classfunction(luaVM, "doesContainObject", "isObjectInACLGroup", ArgumentParserWarn<false, OOP_IsObjectInACLGroup>);
    lua_classfunction(luaVM, "addACL", "aclGroupAddACL");
    lua_classfunction(luaVM, "addObject", "aclGroupAddObject");
    lua_classfunction(luaVM, "removeACL", "aclGroupRemoveACL");
    lua_classfunction(luaVM, "removeObject", "aclGroupRemoveObject");
    lua_classfunction(luaVM, "listACL", "aclGroupListACL");
    lua_classfunction(luaVM, "listObjects", "aclGroupListObjects");
    lua_classfunction(luaVM, "getName", "aclGroupGetName");

    lua_classvariable(luaVM, "name", nullptr, "aclGroupGetName");
    lua_classvariable(luaVM, "aclList", nullptr, "aclGroupListACL");
    lua_classvariable(luaVM, "objects", nullptr, "aclGroupListObjects");

    lua_registerclass(luaVM, "ACLGroup");
}

bool CLuaACLDefs::ACLReload()
{
    return m_pACLManager->Reload();
}

bool CLuaACLDefs::ACLSave()
{
    return m_pACLManager->Save();
}

std::variant<CAccessControlList*, bool> CLuaACLDefs::ACLCreate(lua_State* luaVM, std::string strACLName)
{
    // See that the name doesn't exist already
    CAccessControlList* pACL = m_pACLManager->GetACL(strACLName.c_str());
    if (pACL)
        return false;

    // Create a new ACL with that name
    pACL = m_pACLManager->AddACL(strACLName.c_str());
    CLogger::LogPrintf("ACL: %s: ACL '%s' created\n", GetResourceName(luaVM), pACL->GetName());
    return pACL;
}

bool CLuaACLDefs::ACLDestroy(lua_State* luaVM, CAccessControlList* pACL)
{
    CLogger::LogPrintf("ACL: %s: ACL '%s' deleted\n", GetResourceName(luaVM), pACL->GetName());
    m_pACLManager->DeleteACL(pACL);
    return true;
}

std::variant<CAccessControlList*, bool> CLuaACLDefs::ACLGet(std::string strACLName)
{
    CAccessControlList* pACL = m_pACLManager->GetACL(strACLName.c_str());
    if (!pACL)
        return false;

    return pACL;
}

std::vector<CAccessControlList*> CLuaACLDefs::ACLList()
{
    std::vector<CAccessControlList*> acls;

    for (auto iter = m_pACLManager->ACL_Begin(); iter != m_pACLManager->ACL_End(); ++iter)
        acls.push_back(*iter);

    return acls;
}

std::string CLuaACLDefs::ACLGetName(CAccessControlList* pACL)
{
    return pACL->GetName();
}

bool CLuaACLDefs::ACLGetRight(CAccessControlList* pACL, std::string strRight)
{
    // Grab the type from the name passed
    const char*                         szRightAfterDot = strRight.c_str();
    CAccessControlListRight::ERightType eType;
    if (StringBeginsWith(strRight.c_str(), "command."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_COMMAND;
        szRightAfterDot += 8;
    }
    else if (StringBeginsWith(strRight.c_str(), "function."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_FUNCTION;
        szRightAfterDot += 9;
    }
    else if (StringBeginsWith(strRight.c_str(), "resource."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_RESOURCE;
        szRightAfterDot += 9;
    }
    else if (StringBeginsWith(strRight.c_str(), "general."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_GENERAL;
        szRightAfterDot += 8;
    }
    else
        return false;

    // Grab the right from the name and type
    CAccessControlListRight* pACLRight = pACL->GetRight(szRightAfterDot, eType);
    if (!pACLRight)
        return false;

    return pACLRight->GetRightAccess();
}

bool CLuaACLDefs::ACLSetRight(lua_State* luaVM, CAccessControlList* pACL, std::string strRight, bool bAccess)
{
    // Grab the type from the name passed
    const char*                         szRightAfterDot = strRight.c_str();
    CAccessControlListRight::ERightType eType;
    if (StringBeginsWith(strRight.c_str(), "command."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_COMMAND;
        szRightAfterDot += 8;
    }
    else if (StringBeginsWith(strRight.c_str(), "function."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_FUNCTION;
        szRightAfterDot += 9;
    }
    else if (StringBeginsWith(strRight.c_str(), "resource."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_RESOURCE;
        szRightAfterDot += 9;
    }
    else if (StringBeginsWith(strRight.c_str(), "general."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_GENERAL;
        szRightAfterDot += 8;
    }
    else
        return false;

    // Grab the right from the name and type
    CAccessControlListRight* pACLRight = pACL->GetRight(szRightAfterDot, eType);
    if (pACLRight)
    {
        // Set the new access right
        if (pACLRight->GetRightAccess() != bAccess)
            CLogger::LogPrintf("ACL: %s: Right '%s' changed to %s in ACL '%s'\n", GetResourceName(luaVM), strRight.c_str(), bAccess ? "ALLOW" : "DISALLOW",
                               pACL->GetName());
        pACLRight->SetRightAccess(bAccess);
        if (pACLRight->GetAttributeValue("pending") == "true")
        {
            pACLRight->SetAttributeValue("pending", "false");
            pACLRight->SetAttributeValue("who", GetResourceName(luaVM));
            pACLRight->SetAttributeValue("date", GetLocalTimeString(true));
        }
        return true;
    }

    // Try to add it
    pACLRight = pACL->AddRight(szRightAfterDot, eType, bAccess);
    if (!pACLRight)
        return false;

    // LOGLEVEL_LOW to stop spam from admin resource at new server startup
    CLogger::LogPrintf(LOGLEVEL_LOW, "ACL: %s: Right '%s' %s added in ACL '%s'\n", GetResourceName(luaVM), strRight.c_str(), bAccess ? "ALLOW" : "DISALLOW",
                       pACL->GetName());
    return true;
}

std::vector<std::string> CLuaACLDefs::ACLListRights(CAccessControlList* pACL, std::optional<std::string> strType)
{
    bool                                bAll = true;
    CAccessControlListRight::ERightType eAllowed = static_cast<CAccessControlListRight::ERightType>(-1);

    if (strType.has_value())
    {
        bAll = false;
        if (*strType == "command")
            eAllowed = CAccessControlListRight::RIGHT_TYPE_COMMAND;
        else if (*strType == "function")
            eAllowed = CAccessControlListRight::RIGHT_TYPE_FUNCTION;
        else if (*strType == "resource")
            eAllowed = CAccessControlListRight::RIGHT_TYPE_RESOURCE;
        else if (*strType == "general")
            eAllowed = CAccessControlListRight::RIGHT_TYPE_GENERAL;
        else
            bAll = true;
    }

    std::vector<std::string> rights;

    // Loop through ACL
    for (auto iter = pACL->IterBegin(); iter != pACL->IterEnd(); ++iter)
    {
        // Type
        auto eType = (*iter)->GetRightType();
        if (!bAll && eType != eAllowed)
            continue;

        const char* szPrefix = "unknown.";
        switch (eType)
        {
            case CAccessControlListRight::RIGHT_TYPE_COMMAND:
                szPrefix = "command.";
                break;

            case CAccessControlListRight::RIGHT_TYPE_FUNCTION:
                szPrefix = "function.";
                break;

            case CAccessControlListRight::RIGHT_TYPE_RESOURCE:
                szPrefix = "resource.";
                break;

            case CAccessControlListRight::RIGHT_TYPE_GENERAL:
                szPrefix = "general.";
                break;

            default:
                break;
        }

        // Append right name
        std::string strRightName = szPrefix;
        strRightName += (*iter)->GetRightName();
        rights.push_back(strRightName);
    }

    return rights;
}

bool CLuaACLDefs::ACLRemoveRight(lua_State* luaVM, CAccessControlList* pACL, std::string strRight)
{
    // Grab the type from the name passed
    const char*                         szRightAfterDot = strRight.c_str();
    CAccessControlListRight::ERightType eType;
    if (StringBeginsWith(strRight.c_str(), "command."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_COMMAND;
        szRightAfterDot += 8;
    }
    else if (StringBeginsWith(strRight.c_str(), "function."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_FUNCTION;
        szRightAfterDot += 9;
    }
    else if (StringBeginsWith(strRight.c_str(), "resource."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_RESOURCE;
        szRightAfterDot += 9;
    }
    else if (StringBeginsWith(strRight.c_str(), "general."))
    {
        eType = CAccessControlListRight::RIGHT_TYPE_GENERAL;
        szRightAfterDot += 8;
    }
    else
        return false;

    // Try removing the right
    CAccessControlListRight* pACLRight = pACL->GetRight(szRightAfterDot, eType);
    bool                     bAccess = pACLRight && pACLRight->GetRightAccess();
    if (!pACL->RemoveRight(szRightAfterDot, eType))
        return false;

    CLogger::LogPrintf("ACL: %s: Right '%s' %s removed from ACL '%s'\n", GetResourceName(luaVM), strRight.c_str(), bAccess ? "ALLOW" : "DISALLOW",
                       pACL->GetName());
    return true;
}

std::variant<CAccessControlListGroup*, bool> CLuaACLDefs::ACLCreateGroup(lua_State* luaVM, std::string strGroup)
{
    // Find the ACL specified
    CAccessControlListGroup* pGroup = m_pACLManager->GetGroup(strGroup.c_str());
    if (pGroup)
        return false;

    // Create the group
    pGroup = m_pACLManager->AddGroup(strGroup.c_str());
    CLogger::LogPrintf("ACL: %s: Group '%s' created\n", GetResourceName(luaVM), pGroup->GetGroupName());
    return pGroup;
}

bool CLuaACLDefs::ACLDestroyGroup(lua_State* luaVM, CAccessControlListGroup* pGroup)
{
    CLogger::LogPrintf("ACL: %s: Group '%s' deleted\n", GetResourceName(luaVM), pGroup->GetGroupName());
    m_pACLManager->DeleteGroup(pGroup);
    return true;
}

std::variant<CAccessControlListGroup*, bool> CLuaACLDefs::ACLGetGroup(std::string strGroup)
{
    // Find the ACL specified
    CAccessControlListGroup* pGroup = m_pACLManager->GetGroup(strGroup.c_str());
    if (!pGroup)
        return false;

    return pGroup;
}

std::vector<CAccessControlListGroup*> CLuaACLDefs::ACLGroupList()
{
    std::vector<CAccessControlListGroup*> groups;

    for (auto iter = m_pACLManager->Groups_Begin(); iter != m_pACLManager->Groups_End(); ++iter)
        groups.push_back(*iter);

    return groups;
}

std::string CLuaACLDefs::ACLGroupGetName(CAccessControlListGroup* pGroup)
{
    return pGroup->GetGroupName();
}

bool CLuaACLDefs::ACLGroupAddACL(lua_State* luaVM, CAccessControlListGroup* pGroup, CAccessControlList* pACL)
{
    // Add the ACL to the group
    pGroup->AddACL(pACL);
    CLogger::LogPrintf("ACL: %s: ACL '%s' added to group '%s'\n", GetResourceName(luaVM), pACL->GetName(), pGroup->GetGroupName());
    return true;
}

std::vector<CAccessControlList*> CLuaACLDefs::ACLGroupListACL(CAccessControlListGroup* pGroup)
{
    std::vector<CAccessControlList*> acls;

    for (auto iter = pGroup->IterBeginACL(); iter != pGroup->IterEndACL(); ++iter)
        acls.push_back(*iter);

    return acls;
}

bool CLuaACLDefs::ACLGroupRemoveACL(lua_State* luaVM, CAccessControlListGroup* pGroup, CAccessControlList* pACL)
{
    // Remove the ACL from the group
    pGroup->RemoveACL(pACL);
    CLogger::LogPrintf("ACL: %s: ACL '%s' removed from group '%s'\n", GetResourceName(luaVM), pACL->GetName(), pGroup->GetGroupName());
    return true;
}

bool CLuaACLDefs::ACLGroupAddObject(lua_State* luaVM, CAccessControlListGroup* pGroup, std::string strObject)
{
    if (strObject.length() > 255)
        throw std::invalid_argument("Object name is too long, max length 255, got " + std::to_string(strObject.length()) + ".");

    // Figure out what type of object this is
    const char*                                szObjectAfterDot = strObject.c_str();
    CAccessControlListGroupObject::EObjectType eType;
    if (StringBeginsWith(szObjectAfterDot, "resource."))
    {
        eType = CAccessControlListGroupObject::OBJECT_TYPE_RESOURCE;
        szObjectAfterDot += 9;
    }
    else if (StringBeginsWith(szObjectAfterDot, "user."))
    {
        eType = CAccessControlListGroupObject::OBJECT_TYPE_USER;
        szObjectAfterDot += 5;
    }
    else
        return false;

    // Make sure it doesn't already exist
    if (pGroup->FindObjectMatch(szObjectAfterDot, eType))
        return false;

    // Set it
    pGroup->AddObject(szObjectAfterDot, eType);
    CLogger::LogPrintf("ACL: %s: Object '%s' added to group '%s'\n", GetResourceName(luaVM), strObject.c_str(), pGroup->GetGroupName());
    return true;
}

std::vector<std::string> CLuaACLDefs::ACLGroupListObjects(CAccessControlListGroup* pGroup)
{
    std::vector<std::string> objects;

    for (auto iter = pGroup->IterBeginObjects(); iter != pGroup->IterEndObjects(); ++iter)
    {
        // Put the base type depending on the type
        const char* szPrefix = "";
        switch ((*iter)->GetObjectType())
        {
            case CAccessControlListGroupObject::OBJECT_TYPE_RESOURCE:
                szPrefix = "resource.";
                break;

            case CAccessControlListGroupObject::OBJECT_TYPE_USER:
                szPrefix = "user.";
                break;
        }

        // Append the object name
        std::string strObjectName = szPrefix;
        strObjectName += (*iter)->GetObjectName();
        objects.push_back(strObjectName);
    }

    return objects;
}

bool CLuaACLDefs::ACLGroupRemoveObject(lua_State* luaVM, CAccessControlListGroup* pGroup, std::string strObject)
{
    // Figure out what type of object this is
    const char*                                szObjectAfterDot = strObject.c_str();
    CAccessControlListGroupObject::EObjectType eType;

    if (StringBeginsWith(szObjectAfterDot, "resource."))
    {
        eType = CAccessControlListGroupObject::OBJECT_TYPE_RESOURCE;
        szObjectAfterDot += 9;
    }
    else if (StringBeginsWith(szObjectAfterDot, "user."))
    {
        eType = CAccessControlListGroupObject::OBJECT_TYPE_USER;
        szObjectAfterDot += 5;
    }
    else
        return false;

    // Remove it
    if (!pGroup->RemoveObject(szObjectAfterDot, eType))
        return false;

    CLogger::LogPrintf("ACL: %s: Object '%s' removed from group '%s'\n", GetResourceName(luaVM), strObject.c_str(), pGroup->GetGroupName());
    return true;
}

bool CLuaACLDefs::IsObjectInACLGroup(std::string strObject, CAccessControlListGroup* pGroup)
{
    // Figure out what type of object this is
    const char*                                szObjectAfterDot = strObject.c_str();
    CAccessControlListGroupObject::EObjectType groupObjectType;
    if (StringBeginsWith(szObjectAfterDot, "resource."))
    {
        szObjectAfterDot += 9;
        groupObjectType = CAccessControlListGroupObject::OBJECT_TYPE_RESOURCE;
    }
    else if (StringBeginsWith(szObjectAfterDot, "user."))
    {
        szObjectAfterDot += 5;
        groupObjectType = CAccessControlListGroupObject::OBJECT_TYPE_USER;
    }
    else
        return false;

    return pGroup->FindObjectMatch(szObjectAfterDot, groupObjectType);
}

bool CLuaACLDefs::OOP_IsObjectInACLGroup(CAccessControlListGroup* pGroup, std::string strObject)
{
    return IsObjectInACLGroup(std::move(strObject), pGroup);
}

std::variant<std::nullptr_t, bool> CLuaACLDefs::HasObjectPermissionTo(std::variant<CResource*, CElement*, std::string> object, std::string strRightName,
                                                                      std::optional<bool> bDefault)
{
    CResource*  pResource = std::holds_alternative<CResource*>(object) ? std::get<CResource*>(object) : nullptr;
    CElement*   pElement = std::holds_alternative<CElement*>(object) ? std::get<CElement*>(object) : nullptr;
    std::string strObject = std::holds_alternative<std::string>(object) ? std::get<std::string>(object) : "";

    CAccessControlListGroupObject::EObjectType eObjectType{};
    if (pResource)
    {
        // Grab the resource's name
        strObject = pResource->GetName();
        eObjectType = CAccessControlListGroupObject::OBJECT_TYPE_RESOURCE;
    }
    else if (pElement)
    {
        // Grab the client this player/console/whatever is
        CClient* pClient = pElement->GetClient();
        if (pClient)
        {
            // Get his account
            CAccount* pAccount = pClient->GetAccount();
            if (pAccount)
            {
                // Grab the username
                strObject = pAccount->GetName();
                eObjectType = CAccessControlListGroupObject::OBJECT_TYPE_USER;
            }
        }
    }
    else
    {
        // Extract the object name itself including the type
        const char* szName = CAccessControlListManager::ExtractObjectName(strObject.c_str(), eObjectType);
        strObject = szName ? szName : "";
    }

    // Got a string?
    if (strObject.empty())
        return nullptr;

    // Extract the right name itself including the type
    CAccessControlListRight::ERightType eRightType;
    const char*                         szRightName = CAccessControlListManager::ExtractRightName(strRightName.c_str(), eRightType);
    if (!szRightName)
        return nullptr;

    return m_pACLManager->CanObjectUseRight(strObject.c_str(), eObjectType, szRightName, eRightType, bDefault.value_or(false));
}

std::vector<CAccessControlListGroup*> CLuaACLDefs::ACLObjectGetGroups(std::string strObject)
{
    CAccessControlListGroupObject::EObjectType objectType;
    const char*                                szObjectAfterDot = strObject.c_str();
    if (StringBeginsWith(szObjectAfterDot, "resource."))
    {
        szObjectAfterDot += 9;
        objectType = CAccessControlListGroupObject::OBJECT_TYPE_RESOURCE;
    }
    else if (StringBeginsWith(szObjectAfterDot, "user."))
    {
        szObjectAfterDot += 5;
        objectType = CAccessControlListGroupObject::OBJECT_TYPE_USER;
    }
    else
        throw std::invalid_argument("Object must be either a resource or an user.");

    std::vector<CAccessControlListGroup*> groups;

    for (auto iter = m_pACLManager->Groups_Begin(); iter != m_pACLManager->Groups_End(); ++iter)
    {
        if (!(*iter)->FindObjectMatch(szObjectAfterDot, objectType))
            continue;

        groups.push_back(*iter);
    }
    return groups;
}
