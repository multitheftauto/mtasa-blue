/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        Shared/mods/logic/luadefs/CLuaSharedXMLDefs.h
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#pragma once
#include "luadefs/CLuaDefs.h"
#include "lua/CLuaFunctionParser.h"
#include <unordered_map>
#include <variant>
#include <vector>

class CXMLNode;

class CLuaXMLDefs : public CLuaDefs
{
public:
    static void LoadFunctions();
    static void AddClass(lua_State* luaVM);

    static std::variant<CXMLNode*, bool> xmlCreateFile(lua_State* luaVM, std::string inputPath, std::string rootNodeName);
    static std::variant<CXMLNode*, bool> xmlLoadFile(lua_State* luaVM, std::string fileInput, std::optional<bool> readOnly);
    static std::variant<CXMLNode*, bool> xmlLoadString(lua_State* luaVM, std::string xmlContent);
    static std::variant<CXMLNode*, bool> xmlCopyFile(lua_State* luaVM, CXMLNode* sourceNode, std::string file);
    static bool                          xmlSaveFile(lua_State* luaVM, CXMLNode* node);
    static bool                          xmlUnloadFile(lua_State* luaVM, CXMLNode* node);
    static std::variant<CXMLNode*, bool> xmlCreateChild(CXMLNode* node, std::string childName);
    static bool                          xmlDestroyNode(CXMLNode* node);
    static std::variant<CXMLNode*, bool> xmlNodeFindChild(CXMLNode* node, std::string tagName, std::uint32_t index);

    static std::variant<std::vector<CXMLNode*>, CXMLNode*, bool> xmlNodeGetChildren(CXMLNode* node, std::optional<std::uint32_t> index);
    static std::variant<CXMLNode*, bool>                         xmlNodeGetParent(CXMLNode* node);
    static std::string                                           xmlNodeGetValue(CXMLNode* node);
    static std::unordered_map<std::string, std::string>          xmlNodeGetAttributes(CXMLNode* node);
    static std::variant<std::string, bool>                       xmlNodeGetAttribute(CXMLNode* node, std::string attributeName);
    static std::string                                           xmlNodeGetName(CXMLNode* node);

    static bool xmlNodeSetValue(CXMLNode* node, std::string value, std::optional<bool> useCDATA);
    static bool xmlNodeSetAttribute(CXMLNode* node, std::string attributeName, std::optional<std::string> attributeValue);
    static bool xmlNodeSetName(CXMLNode* node, std::string tagName);
};
