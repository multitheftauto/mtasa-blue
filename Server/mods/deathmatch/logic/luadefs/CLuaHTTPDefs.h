/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaHTTPDefs.h
 *  PURPOSE:     Lua HTTP webserver definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "CLuaDefs.h"

class CResourceHTMLItem;

// This class is for functions are only available to HTTPD scripts.

class CLuaHTTPDefs : public CLuaDefs
{
public:
    static void LoadFunctions(lua_State* luaVM);

    static bool httpWrite(lua_State* luaVM, std::string data, std::optional<std::uint32_t> length);
    static bool httpSetResponseHeader(lua_State* luaVM, std::string headerName, std::string headerValue);
    static bool httpSetResponseCookie(lua_State* luaVM, std::string cookieName, std::string cookieValue);
    static bool httpSetResponseCode(lua_State* luaVM, std::uint32_t code);
    static bool httpClear(lua_State* luaVM);
    static bool httpRequestLogin(lua_State* luaVM);

private:
    static CResourceHTMLItem* GetCurrentHTMLItem(lua_State* luaVM);
};
