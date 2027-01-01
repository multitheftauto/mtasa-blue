/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/luadefs/CLuaHTTPDefs.cpp
 *  PURPOSE:     Lua HTTP webserver definitions class
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaHTTPDefs.h"
#include "CResourceHTMLItem.h"
#include "lua/CLuaFunctionParser.h"

CResourceHTMLItem* CLuaHTTPDefs::GetCurrentHTMLItem(lua_State* luaVM)
{
    CLuaMain* luaMain = m_pLuaManager->GetVirtualMachine(luaVM);
    if (!luaMain)
    {
        m_pScriptDebugging->LogError(luaVM, lua_tostring(luaVM, lua_upvalueindex(1)));
        return nullptr;
    }

    CResourceFile* file = luaMain->GetResourceFile();
    if (!file || file->GetType() != CResourceHTMLItem::RESOURCE_FILE_TYPE_HTML)
    {
        m_pScriptDebugging->LogError(luaVM, "%s: Can only be used in HTML scripts", lua_tostring(luaVM, lua_upvalueindex(1)));
        return nullptr;
    }

    return static_cast<CResourceHTMLItem*>(file);
}

void CLuaHTTPDefs::LoadFunctions(lua_State* luaVM)
{
    // Register these funcs for that VM
    lua_register(luaVM, "httpWrite", (ArgumentParserWarn<false, httpWrite>));
    lua_register(luaVM, "httpSetResponseHeader", (ArgumentParserWarn<false, httpSetResponseHeader>));
    lua_register(luaVM, "httpSetResponseCookie", (ArgumentParserWarn<false, httpSetResponseCookie>));
    lua_register(luaVM, "httpSetResponseCode", (ArgumentParserWarn<false, httpSetResponseCode>));
    lua_register(luaVM, "httpClear", (ArgumentParserWarn<false, httpClear>));
    lua_register(luaVM, "httpRequestLogin", (ArgumentParserWarn<false, httpRequestLogin>));
}

bool CLuaHTTPDefs::httpWrite(lua_State* luaVM, std::string data, std::optional<std::uint32_t> length)
{
    CResourceHTMLItem* html = GetCurrentHTMLItem(luaVM);
    if (!html)
        return false;

    const size_t pageLength = length ? static_cast<size_t>(*length) : data.size();
    html->AppendToPageBuffer(data.c_str(), pageLength);
    return true;
}

bool CLuaHTTPDefs::httpSetResponseHeader(lua_State* luaVM, std::string headerName, std::string headerValue)
{
    CResourceHTMLItem* html = GetCurrentHTMLItem(luaVM);
    if (!html)
        return false;

    html->SetResponseHeader(headerName.c_str(), headerValue.c_str());
    return true;
}

bool CLuaHTTPDefs::httpSetResponseCookie(lua_State* luaVM, std::string cookieName, std::string cookieValue)
{
    CResourceHTMLItem* html = GetCurrentHTMLItem(luaVM);
    if (!html)
        return false;

    html->SetResponseCookie(cookieName.c_str(), cookieValue.c_str());
    return true;
}

bool CLuaHTTPDefs::httpSetResponseCode(lua_State* luaVM, std::uint32_t code)
{
    CResourceHTMLItem* html = GetCurrentHTMLItem(luaVM);
    if (!html)
        return false;

    html->SetResponseCode(static_cast<int>(code));
    return true;
}

bool CLuaHTTPDefs::httpClear(lua_State* luaVM)
{
    CResourceHTMLItem* html = GetCurrentHTMLItem(luaVM);
    if (!html)
        return false;

    html->ClearPageBuffer();
    return true;
}

bool CLuaHTTPDefs::httpRequestLogin(lua_State* luaVM)
{
    CResourceHTMLItem* html = GetCurrentHTMLItem(luaVM);
    if (!html)
        return false;

    char szName[255];
    sprintf(szName, "Basic realm=\"%s\"", m_pMainConfig->GetServerName().c_str());
    html->SetResponseHeader("WWW-Authenticate", szName);
    html->SetResponseCode(401);
    return true;
}
