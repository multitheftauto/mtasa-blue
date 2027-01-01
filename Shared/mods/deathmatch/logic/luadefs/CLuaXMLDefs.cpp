/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        Shared/mods/logic/luadefs/CLuaXMLDefs.cpp
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "CLuaXMLDefs.h"
#include "lua/CLuaFunctionParser.h"
#include <limits>

#ifndef MTA_CLIENT
    #include "CGame.h"
    #include "CMainConfig.h"
#endif

static void CheckCanModifyOtherResource(CResource* pThisResource, CResource* pOtherResource)
{
#ifndef MTA_CLIENT
    if (GetResourceModifyScope(pThisResource, pOtherResource) == eResourceModifyScope::NONE)
        throw std::invalid_argument("ModifyOtherObjects in ACL denied resource " + std::string(pThisResource->GetName()) + " to access " +
                                    std::string(pOtherResource->GetName()));
#else
    (void)pThisResource;
    (void)pOtherResource;
#endif
}

static void CheckCanAccessOtherResourceFile(CResource* pThisResource, CResource* pOtherResource, const std::string& strAbsPath, bool* pbReadOnly)
{
#ifndef MTA_CLIENT
    if (!g_pGame->GetConfig()->IsDatabaseCredentialsProtectionEnabled())
        return;

    // Is other resource different and requested access denied
    if ((pThisResource != pOtherResource) && pOtherResource->IsFileDbConnectMysqlProtected(strAbsPath, pbReadOnly ? *pbReadOnly : false))
    {
        // No access - See if we can change to readonly
        if (pbReadOnly && *pbReadOnly == false)
        {
            if (!pOtherResource->IsFileDbConnectMysqlProtected(strAbsPath, true))
            {
                *pbReadOnly = true;
                return;
            }
        }
        throw std::invalid_argument("Database credentials protection denied resource " + std::string(pThisResource->GetName()) + " to access " +
                                    std::string(pOtherResource->GetName()));
    }
#else
    (void)pThisResource;
    (void)pOtherResource;
    (void)strAbsPath;
    (void)pbReadOnly;
#endif
}

void CLuaXMLDefs::LoadFunctions()
{
    constexpr static const std::pair<const char*, lua_CFunction> functions[]{
        {"xmlCreateFile", ArgumentParserWarn<false, xmlCreateFile>},
        {"xmlLoadFile", ArgumentParserWarn<false, xmlLoadFile>},
        {"xmlLoadString", ArgumentParser<xmlLoadString>},
        {"xmlCopyFile", ArgumentParserWarn<false, xmlCopyFile>},
        {"xmlSaveFile", ArgumentParserWarn<false, xmlSaveFile>},
        {"xmlUnloadFile", ArgumentParserWarn<false, xmlUnloadFile>},
        {"xmlCreateChild", ArgumentParserWarn<false, xmlCreateChild>},
        {"xmlDestroyNode", ArgumentParserWarn<false, xmlDestroyNode>},
        {"xmlFindChild", ArgumentParserWarn<false, xmlNodeFindChild>},

        {"xmlNodeGetChildren", ArgumentParserWarn<false, xmlNodeGetChildren>},
        {"xmlNodeGetParent", ArgumentParserWarn<false, xmlNodeGetParent>},
        {"xmlNodeGetValue", ArgumentParserWarn<false, xmlNodeGetValue>},
        {"xmlNodeGetAttributes", ArgumentParserWarn<false, xmlNodeGetAttributes>},
        {"xmlNodeGetAttribute", ArgumentParserWarn<false, xmlNodeGetAttribute>},
        {"xmlNodeGetName", ArgumentParserWarn<false, xmlNodeGetName>},

        {"xmlNodeSetValue", ArgumentParserWarn<false, xmlNodeSetValue>},
        {"xmlNodeSetAttribute", ArgumentParserWarn<false, xmlNodeSetAttribute>},
        {"xmlNodeSetName", ArgumentParserWarn<false, xmlNodeSetName>},
    };

    // Add functions
    for (const auto& [name, func] : functions)
        CLuaCFunctions::AddFunction(name, func);
}

void CLuaXMLDefs::AddClass(lua_State* luaVM)
{
    lua_newclass(luaVM);

    lua_classfunction(luaVM, "load", "xmlLoadFile");
    lua_classfunction(luaVM, "loadstring", "xmlLoadString");
    lua_classfunction(luaVM, "unload", "xmlUnloadFile");
    lua_classfunction(luaVM, "copy", "xmlCopyFile");
    lua_classfunction(luaVM, "create", "xmlCreateFile");
    lua_classfunction(luaVM, "destroy", "xmlDestroyNode");
#ifndef MTA_CLIENT
    lua_classfunction(luaVM, "loadMapData", "loadMapData");
    lua_classfunction(luaVM, "saveMapData", "saveMapData");
#endif  // !MTA_CLIENT

    lua_classfunction(luaVM, "getValue", "xmlNodeGetValue");
    lua_classfunction(luaVM, "setAttribute", "xmlNodeSetAttribute");
    lua_classfunction(luaVM, "setValue", "xmlNodeSetValue");
    lua_classfunction(luaVM, "saveFile", "xmlSaveFile");
    lua_classfunction(luaVM, "createChild", "xmlCreateChild");
    lua_classfunction(luaVM, "findChild", "xmlFindChild");
    lua_classfunction(luaVM, "setName", "xmlNodeSetName");

    lua_classfunction(luaVM, "getAttributes", "xmlNodeGetAttributes");
    lua_classfunction(luaVM, "getChildren", "xmlNodeGetChildren");
    lua_classfunction(luaVM, "getName", "xmlNodeGetName");
    lua_classfunction(luaVM, "getParent", "xmlNodeGetParent");
    lua_classfunction(luaVM, "getAttribute", "xmlNodeGetAttribute");

    lua_classvariable(luaVM, "value", "xmlNodeSetValue", "xmlNodeGetValue");
    lua_classvariable(luaVM, "name", "xmlNodeSetName", "xmlNodeGetName");
    lua_classvariable(luaVM, "attributes", nullptr, "xmlNodeGetAttributes");
    lua_classvariable(luaVM, "children", nullptr, "xmlNodeGetChildren");
    lua_classvariable(luaVM, "parent", nullptr, "xmlNodeGetParent");

    lua_registerclass(luaVM, "XML");
}

std::variant<CXMLNode*, bool> CLuaXMLDefs::xmlCreateFile(lua_State* luaVM, std::string inputPath, std::string rootNodeName)
{
#ifndef MTA_CLIENT
    if (lua_type(luaVM, 3) == LUA_TLIGHTUSERDATA)
        m_pScriptDebugging->LogCustom(luaVM, "xmlCreateFile may be using an outdated syntax. Please check and update.");
#endif  // !MTA_CLIENT

    // Grab our resource
    CLuaMain&   luaMain = lua_getownercluamain(luaVM);
    CResource*  thisResource = luaMain.GetResource();
    CResource*  otherResource = thisResource;
    std::string strPath;

    if (!CResourceManager::ParseResourcePathInput(inputPath, otherResource, &strPath, nullptr))
        return false;

    CheckCanModifyOtherResource(thisResource, otherResource);
    CheckCanAccessOtherResourceFile(thisResource, otherResource, strPath, nullptr);

    // Make sure the dir exists so we can successfully make the file
    MakeSureDirExists(strPath);

    CXMLFile* xmlFile = luaMain.CreateXML(strPath.c_str());
    if (!xmlFile)
        return false;

    CXMLNode* rootNode = xmlFile->CreateRootNode(rootNodeName);
    if (!rootNode)
    {
        // Destroy it if we failed
        luaMain.DestroyXML(xmlFile);
        return false;
    }

    return rootNode;
}

std::variant<CXMLNode*, bool> CLuaXMLDefs::xmlLoadFile(lua_State* luaVM, std::string fileInput, std::optional<bool> readOnly)
{
#ifndef MTA_CLIENT
    if (lua_type(luaVM, 2) == LUA_TLIGHTUSERDATA)
        m_pScriptDebugging->LogCustom(luaVM, "xmlLoadFile may be using an outdated syntax. Please check and update.");
#endif  // !MTA_CLIENT

    // Grab our resource
    CLuaMain&   luaMain = lua_getownercluamain(luaVM);
    CResource*  thisResource = luaMain.GetResource();
    CResource*  otherResource = thisResource;
    bool        bReadOnly = readOnly.value_or(false);
    std::string strPath;

    if (!CResourceManager::ParseResourcePathInput(fileInput, otherResource, &strPath))
        return false;

    CheckCanModifyOtherResource(thisResource, otherResource);
    CheckCanAccessOtherResourceFile(thisResource, otherResource, strPath, &bReadOnly);

    // Make sure the dir exists so we can successfully make the file
    MakeSureDirExists(strPath);

    CXMLFile* xmlFile = luaMain.CreateXML(strPath.c_str(), true, bReadOnly);
    if (!xmlFile)
        return false;

    if (xmlFile->Parse())
    {
        // Grab the root node. If it didn't exist, create one
        CXMLNode* rootNode = xmlFile->GetRootNode();
        if (!rootNode)
            rootNode = xmlFile->CreateRootNode("root");

        if (rootNode)
            return rootNode;
    }
    else if (FileExists(strPath))
    {
        std::string strError;
        xmlFile->GetLastError(strError);
        luaMain.DestroyXML(xmlFile);

        if (!strError.empty())
            throw std::invalid_argument("Unable to read XML file " + fileInput + ": " + strError);

        return false;
    }

    // Destroy it if we failed
    luaMain.DestroyXML(xmlFile);
    return false;
}

std::variant<CXMLNode*, bool> CLuaXMLDefs::xmlLoadString(lua_State* luaVM, std::string xmlContent)
{
    CLuaMain& luaMain = lua_getownercluamain(luaVM);
    CXMLNode* rootNode = luaMain.ParseString(xmlContent.c_str());

    if (rootNode && rootNode->IsValid())
        return rootNode;

    m_pScriptDebugging->LogCustom(luaVM, "Unable to load XML string");
    return false;
}

std::variant<CXMLNode*, bool> CLuaXMLDefs::xmlCopyFile(lua_State* luaVM, CXMLNode* sourceNode, std::string file)
{
#ifndef MTA_CLIENT
    if (lua_type(luaVM, 3) == LUA_TLIGHTUSERDATA)
        m_pScriptDebugging->LogCustom(luaVM, "xmlCopyFile may be using an outdated syntax. Please check and update.");
#endif  // !MTA_CLIENT

    // Grab our resource
    CLuaMain&   luaMain = lua_getownercluamain(luaVM);
    CResource*  thisResource = luaMain.GetResource();
    CResource*  otherResource = thisResource;
    std::string strPath;

    if (!CResourceManager::ParseResourcePathInput(file, otherResource, &strPath, nullptr))
        return false;

    CheckCanModifyOtherResource(thisResource, otherResource);
    CheckCanAccessOtherResourceFile(thisResource, otherResource, strPath, nullptr);

    // Make sure the dir exists so we can successfully make the file
    MakeSureDirExists(strPath);

    // Grab the roots tag name
    const std::string rootTagName = sourceNode->GetTagName();

    // Create the new XML file and its root node
    CXMLFile* newXML = luaMain.CreateXML(strPath.c_str());
    if (!newXML)
        return false;

    CXMLNode* newRoot = newXML->CreateRootNode(rootTagName);
    if (newRoot)
    {
        // Copy over the attributes from the root
        const int attributeCount = sourceNode->GetAttributes().Count();
        for (int i = 0; i < attributeCount; i++)
        {
            CXMLAttribute* attribute = sourceNode->GetAttributes().Get(i);
            if (attribute)
                newRoot->GetAttributes().Create(*attribute);
        }

        // Copy the stuff from the given source node to the destination root
        if (sourceNode->CopyChildrenInto(newRoot, true))
            return newRoot;
    }

    // Delete the XML again
    luaMain.DestroyXML(newXML);
    return false;
}

bool CLuaXMLDefs::xmlSaveFile(lua_State* luaVM, CXMLNode* node)
{
    return lua_getownercluamain(luaVM).SaveXML(node);
}

bool CLuaXMLDefs::xmlUnloadFile(lua_State* luaVM, CXMLNode* node)
{
    return lua_getownercluamain(luaVM).DestroyXML(node);
}

std::variant<CXMLNode*, bool> CLuaXMLDefs::xmlCreateChild(CXMLNode* node, std::string childName)
{
    CXMLNode* subNode = node->CreateSubNode(childName.c_str());
    if (subNode)
        return subNode;

    return false;
}

bool CLuaXMLDefs::xmlDestroyNode(CXMLNode* node)
{
    // Grab the parent so that we can delete this node from it
    CXMLNode* parent = node->GetParent();
    if (!parent)
        return false;

    parent->DeleteSubNode(node);
    return true;
}

std::variant<CXMLNode*, bool> CLuaXMLDefs::xmlNodeFindChild(CXMLNode* node, std::string tagName, std::uint32_t index)
{
    CXMLNode* foundNode = node->FindSubNode(tagName.c_str(), index);
    if (foundNode)
        return foundNode;

    return false;
}

std::variant<std::vector<CXMLNode*>, CXMLNode*, bool> CLuaXMLDefs::xmlNodeGetChildren(CXMLNode* node, std::optional<std::uint32_t> index)
{
    const bool getAllChildren = !index.has_value() || *index == std::numeric_limits<std::uint32_t>::max();
    if (!getAllChildren)
    {
        CXMLNode* foundNode = node->GetSubNode(*index);
        if (foundNode)
            return foundNode;

        return false;
    }

    std::vector<CXMLNode*> children;
    for (auto iter = node->ChildrenBegin(); iter != node->ChildrenEnd(); ++iter)
        children.push_back(*iter);

    return children;
}

std::variant<CXMLNode*, bool> CLuaXMLDefs::xmlNodeGetParent(CXMLNode* node)
{
    CXMLNode* parent = node->GetParent();
    if (parent)
        return parent;

    return false;
}

std::string CLuaXMLDefs::xmlNodeGetValue(CXMLNode* node)
{
    return node->GetTagContent();
}

std::unordered_map<std::string, std::string> CLuaXMLDefs::xmlNodeGetAttributes(CXMLNode* node)
{
    std::unordered_map<std::string, std::string> attributes;
    for (auto iter = node->GetAttributes().ListBegin(); iter != node->GetAttributes().ListEnd(); ++iter)
        attributes.emplace((*iter)->GetName(), (*iter)->GetValue());

    return attributes;
}

std::variant<std::string, bool> CLuaXMLDefs::xmlNodeGetAttribute(CXMLNode* node, std::string attributeName)
{
    CXMLAttribute* pAttribute = node->GetAttributes().Find(attributeName.c_str());
    if (!pAttribute)
        return false;

    return pAttribute->GetValue();
}

std::string CLuaXMLDefs::xmlNodeGetName(CXMLNode* node)
{
    return node->GetTagName();
}

bool CLuaXMLDefs::xmlNodeSetValue(CXMLNode* node, std::string value, std::optional<bool> useCDATA)
{
    node->SetTagContent(value.c_str(), useCDATA.value_or(false));
    return true;
}

bool CLuaXMLDefs::xmlNodeSetAttribute(CXMLNode* node, std::string attributeName, std::optional<std::string> attributeValue)
{
    if (attributeValue.has_value())
    {
        CXMLAttribute* pAttribute = node->GetAttributes().Create(attributeName.c_str());
        if (!pAttribute)
            return false;

        pAttribute->SetValue(attributeValue->c_str());
        return true;
    }

    CXMLAttribute* pAttribute = node->GetAttributes().Find(attributeName.c_str());
    if (!pAttribute)
        return false;

    delete pAttribute;
    return true;
}

bool CLuaXMLDefs::xmlNodeSetName(CXMLNode* node, std::string tagName)
{
    node->SetTagName(tagName);
    return true;
}
