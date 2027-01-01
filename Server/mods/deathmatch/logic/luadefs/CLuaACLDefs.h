/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaACLDefs.h
 *  PURPOSE:     Lua ACL function definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CLuaACLDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static bool ACLReload();
    static bool ACLSave();

    static std::variant<CAccessControlList*, bool> ACLCreate(lua_State* luaVM, std::string strACLName);
    static bool                                    ACLDestroy(lua_State* luaVM, CAccessControlList* pACL);

    static std::variant<CAccessControlList*, bool> ACLGet(std::string strACLName);
    static std::vector<CAccessControlList*>        ACLList();

    static std::string              ACLGetName(CAccessControlList* pACL);
    static bool                     ACLGetRight(CAccessControlList* pACL, std::string strRight);
    static bool                     ACLSetRight(lua_State* luaVM, CAccessControlList* pACL, std::string strRight, bool bAccess);
    static std::vector<std::string> ACLListRights(CAccessControlList* pACL, std::optional<std::string> strType);
    static bool                     ACLRemoveRight(lua_State* luaVM, CAccessControlList* pACL, std::string strRight);

    static std::variant<CAccessControlListGroup*, bool> ACLCreateGroup(lua_State* luaVM, std::string strGroup);
    static bool                                         ACLDestroyGroup(lua_State* luaVM, CAccessControlListGroup* pGroup);

    static std::variant<CAccessControlListGroup*, bool> ACLGetGroup(std::string strGroup);
    static std::vector<CAccessControlListGroup*>        ACLGroupList();

    static std::string                      ACLGroupGetName(CAccessControlListGroup* pGroup);
    static bool                             ACLGroupAddACL(lua_State* luaVM, CAccessControlListGroup* pGroup, CAccessControlList* pACL);
    static std::vector<CAccessControlList*> ACLGroupListACL(CAccessControlListGroup* pGroup);
    static bool                             ACLGroupRemoveACL(lua_State* luaVM, CAccessControlListGroup* pGroup, CAccessControlList* pACL);
    static bool                             ACLGroupAddObject(lua_State* luaVM, CAccessControlListGroup* pGroup, std::string strObject);
    static std::vector<std::string>         ACLGroupListObjects(CAccessControlListGroup* pGroup);
    static bool                             ACLGroupRemoveObject(lua_State* luaVM, CAccessControlListGroup* pGroup, std::string strObject);

    static bool IsObjectInACLGroup(std::string strObject, CAccessControlListGroup* pGroup);
    static bool OOP_IsObjectInACLGroup(CAccessControlListGroup* pGroup, std::string strObject);

    static std::variant<std::nullptr_t, bool> HasObjectPermissionTo(std::variant<CResource*, CElement*, std::string> object, std::string strRightName,
                                                                    std::optional<bool> bDefault);

    static std::vector<CAccessControlListGroup*> ACLObjectGetGroups(std::string strObject);
};
