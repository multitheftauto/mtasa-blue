/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        game_sa/CWorldSA.cpp
 *  PURPOSE:     Game world/entity logic
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include <numbers>
#include <multiplayer/CMultiplayer.h>
#include <core/CCoreInterface.h>
#include "CGameSA.h"
#include "CPoolsSA.h"
#include "CWorldSA.h"
#include "CColModelSA.h"
#include "gamesa_renderware.h"
#include "CCollisionSA.h"

extern CCoreInterface* g_pCore;
extern CGameSA*        pGame;

#define ARRAY_SurfaceInfos 0xB79538

namespace
{
    extern const unsigned char aOriginalSurfaceInfo[2292];
}

CWorldSA::CWorldSA()
{
    m_pSurfaceInfo = reinterpret_cast<CSurfaceType*>(ARRAY_SurfaceInfos);

    InstallHooks();
}

CSurfaceType* CWorldSA::GetSurfaceInfo()
{
    return m_pSurfaceInfo;
}

void CWorldSA::ResetAllSurfaceInfo()
{
#if 0
    // Verification code for the embedded surface infos byte array:
    // GTA's surface infos are not embedded in the binary. You have to connect to a server
    // and then disconnect (the server MUST NOT modify the surface infos) to run the code below.
    // Checks if surface infos are byte-equal to the embedded original surface info bytes
    assert(memcmp(m_pSurfaceInfo, aOriginalSurfaceInfo, sizeof(CSurfaceType)) == 0);
#endif

    const auto iSurfaceInfo = reinterpret_cast<intptr_t>(m_pSurfaceInfo);
    const auto iOriginalSurfaceInfo = reinterpret_cast<intptr_t>(&aOriginalSurfaceInfo[0]);

    const size_t sOffset = offsetof(CSurfaceType, CSurfaceType::surfType);
    const size_t sSize = sizeof(CSurfaceType) - sOffset;

    memcpy((void*)(iSurfaceInfo + sOffset), (void*)(iOriginalSurfaceInfo + sOffset), sSize);
}

bool CWorldSA::ResetSurfaceInfo(short sSurfaceID)
{
    if (sSurfaceID >= EColSurfaceValue::DEFAULT && sSurfaceID <= EColSurfaceValue::SIZE)
    {
        const auto iSurfaceInfo = reinterpret_cast<intptr_t>(m_pSurfaceInfo);
        const auto iOriginalSurfaceInfo = reinterpret_cast<intptr_t>(&aOriginalSurfaceInfo[0]);

        const size_t sOffset = offsetof(CSurfaceType, CSurfaceType::surfType) + sizeof(SurfaceInfo_c) * sSurfaceID;
        const size_t sSize = sizeof(SurfaceInfo_c);

        memcpy((void*)(iSurfaceInfo + sOffset), (void*)(iOriginalSurfaceInfo + sOffset), sSize);
        return true;
    }

    return false;
}

DWORD CONTINUE_CWorld_FallenPeds = 0x00565CBA;
DWORD CONTINUE_CWorld_FallenCars = 0x00565E8A;

static bool IsUnderWorldWarpEnabled()
{
    return pGame && pGame->IsUnderWorldWarpEnabled();
}

static void __declspec(naked) HOOK_FallenPeds()
{
    MTA_VERIFY_HOOK_LOCAL_SIZE;

    // clang-format off
    __asm
    {
        call    IsUnderWorldWarpEnabled
        test    al, al
        jnz     continueWithOriginalCode
        ret

        continueWithOriginalCode:
        sub     esp, 2Ch
        push    ebx
        mov     ebx, ds:0B74490h
        jmp     CONTINUE_CWorld_FallenPeds
    }
    // clang-format on
}

static void __declspec(naked) HOOK_FallenCars()
{
    MTA_VERIFY_HOOK_LOCAL_SIZE;

    // clang-format off
    __asm
    {
        call    IsUnderWorldWarpEnabled
        test    al, al
        jnz     continueWithOriginalCode
        ret

        continueWithOriginalCode:
        sub     esp, 2Ch
        push    ebx
        mov     ebx, ds:0B74494h
        jmp     CONTINUE_CWorld_FallenCars
    }
    // clang-format on
}

void CWorldSA::InstallHooks()
{
    HookInstall(0x565CB0, (DWORD)HOOK_FallenPeds, 10);
    HookInstall(0x565E80, (DWORD)HOOK_FallenCars, 10);
}

void CWorldSA::Add(CEntity* pEntity, eDebugCaller CallerId)
{
    CEntitySA* pEntitySA = dynamic_cast<CEntitySA*>(pEntity);

    if (pEntitySA)
    {
        CEntitySAInterface* pInterface = pEntitySA->GetInterface();
        if (pInterface->IsPlaceableVTBL())
        {
            SString strMessage("Caller: %i ", CallerId);
            LogEvent(506, "CWorld::Add ( CEntity * ) Crash", "", strMessage);
        }
        DWORD dwEntity = (DWORD)pEntitySA->GetInterface();
        DWORD dwFunction = FUNC_Add;
        // clang-format off
        __asm
        {
            push    dwEntity
            call    dwFunction
            add     esp, 4
        }
        // clang-format on
    }
}

void CWorldSA::Add(CEntitySAInterface* entityInterface, eDebugCaller CallerId)
{
    DWORD dwFunction = FUNC_Add;
    if (entityInterface->IsPlaceableVTBL())
    {
        SString strMessage("Caller: %i ", CallerId);
        LogEvent(506, "CWorld::Add ( CEntitySAInterface * ) Crash", "", strMessage);
    }
    // clang-format off
    __asm
    {
        push    entityInterface
        call    dwFunction
        add     esp, 4
    }
    // clang-format on
}

void CWorldSA::Remove(CEntity* pEntity, eDebugCaller CallerId)
{
    CEntitySA* pEntitySA = dynamic_cast<CEntitySA*>(pEntity);

    if (pEntitySA)
    {
        CEntitySAInterface* pInterface = pEntitySA->GetInterface();
        if (pInterface->IsPlaceableVTBL())
        {
            SString strMessage("Caller: %i ", CallerId);
            LogEvent(507, "CWorld::Remove ( CEntity * ) Crash", "", strMessage);
        }
        DWORD dwEntity = (DWORD)pInterface;
        DWORD dwFunction = FUNC_Remove;
        // clang-format off
        __asm
        {
            push    dwEntity
            call    dwFunction
            add     esp, 4
        }
        // clang-format on
    }
}

void CWorldSA::Remove(CEntitySAInterface* entityInterface, eDebugCaller CallerId)
{
    if (entityInterface->IsPlaceableVTBL())
    {
        SString strMessage("Caller: %i ", CallerId);
        LogEvent(507, "CWorld::Remove ( CEntitySAInterface * ) Crash", "", strMessage);
    }
    DWORD dwFunction = FUNC_Remove;
    // clang-format off
    __asm
    {
        push    entityInterface
        call    dwFunction
        add     esp, 4

    /*  mov     ecx, entityInterface
        mov     esi, [ecx]
        push    1
        call    dword ptr [esi+8]*/
    }
    // clang-format on
}

void CWorldSA::RemoveReferencesToDeletedObject(CEntitySAInterface* entity)
{
    DWORD dwFunc = FUNC_RemoveReferencesToDeletedObject;
    DWORD dwEntity = (DWORD)entity;
    // clang-format off
    __asm
    {
        push    dwEntity
        call    dwFunc
        add     esp, 4
    }
    // clang-format on
}

void ConvertMatrixToEulerAngles(const CMatrix_Padded& matrixPadded, float& fX, float& fY, float& fZ)
{
    // Convert the given matrix to a padded matrix
    // CMatrix_Padded matrixPadded ( Matrix );

    // Grab its pointer and call gta's func
    const CMatrix_Padded* pMatrixPadded = &matrixPadded;
    DWORD                 dwFunc = FUNC_CMatrix__ConvertToEulerAngles;

    float* pfX = &fX;
    float* pfY = &fY;
    float* pfZ = &fZ;
    int    iUnknown = 21;
    // clang-format off
    __asm
    {
        push    iUnknown
            push    pfZ
            push    pfY
            push    pfX
            mov     ecx, pMatrixPadded
            call    dwFunc
    }
    // clang-format on
}

auto CWorldSA::ProcessLineAgainstMesh(CEntitySAInterface* targetEntity, CVector start, CVector end) -> SProcessLineOfSightMaterialInfoResult
{
    assert(targetEntity);

    SProcessLineOfSightMaterialInfoResult ret;

    struct Context
    {
        float               minHitDistSq{};          //< [squared] hit distance from the line segment's origin
        CVector             originOS, endOS, dirOS;  //< Line origin, end and dir [in object space]
        CMatrix             entMat, entInvMat;       //< The hit entity's matrix, and it's inverse
        RpTriangle*         hitTri{};                //< The triangle hit
        RpAtomic*           hitAtomic{};             //< The atomic of the hit triangle's geometry
        RpGeometry*         hitGeo{};                //< The geometry of the hit triangle
        CVector             hitBary{};               //< Barycentric coordinates [on the hit triangle] of the hit
        CVector             hitPosOS{};              //< Hit position in object space
        CEntitySAInterface* entity{};                //< The hit entity
    } c = {};

    c.entity = targetEntity;

    if (!c.entity->m_pRwObject)
    {
        return ret;  // isValid will be false in this case
    }

    // Get matrix, and it's inverse
    if (c.entity->matrix)
        c.entity->matrix->ConvertToMatrix(c.entMat);
    else
    {
        c.entMat.SetPosition(c.entity->m_transform.m_translate);
        c.entMat.SetRotation(CVector{0.0f, 0.0f, c.entity->m_transform.m_heading});
    }
    c.entInvMat = c.entMat.Inverse();

    // ...to transform the line origin and end into object space
    c.originOS = c.entInvMat.TransformVector(start);
    c.endOS = c.entInvMat.TransformVector(end);
    c.dirOS = c.endOS - c.originOS;
    c.minHitDistSq = c.dirOS.LengthSquared();  // By setting it to this value we avoid collisions that would be detected after the line segment
    // [but are still ont the ray]

    // Do raycast against the DFF to get hit position material UV and name
    // This is very slow
    // Perhaps we could parallelize it somehow? [OpenMP?]
    const auto ProcessOneAtomic = [](RpAtomic* a, void* data)
    {
        Context* const c = static_cast<Context*>(data);
        RwFrame* const f = RpAtomicGetFrame(a);

        const auto GetFrameCMatrix = [](RwFrame* f)
        {
            CMatrix out;
            pGame->GetRenderWare()->RwMatrixToCMatrix(*RwFrameGetMatrix(f), out);
            return out;
        };

        // Atomic not visible
        if (!a->renderCallback || !(a->object.object.flags & 0x04 /*rpATOMICRENDER*/))
        {
            return true;
        }

        // Sometimes atomics have no geometry [I don't think that should be possible, but okay]
        RpGeometry* const geo = a->geometry;
        if (!geo)
        {
            return true;
        }

        // Calculate transformation by traversing the hierarchy from the bottom (this frame) -> top (root frame)
        CMatrix localToObjTransform{};
        for (RwFrame* i = f; i && i != i->root; i = RwFrameGetParent(i))
        {
            localToObjTransform = GetFrameCMatrix(i) * localToObjTransform;
        }
        const CMatrix objToLocalTransform = localToObjTransform.Inverse();

        const auto ObjectToLocalSpace = [&](const CVector& in) { return objToLocalTransform.TransformVector(in); };

        // Transform from object space, into local (the frame's) space
        const CVector localOrigin = ObjectToLocalSpace(c->originOS);
        const CVector localEnd = ObjectToLocalSpace(c->endOS);

#if 0
            if (!CCollisionSA::TestLineSphere(
                CColLineSA{localOrigin, 0.f, localEnd, 0.f},
                reinterpret_cast<CColSphereSA&>(*RpAtomicGetBoundingSphere(a)) // Fine for now
            )) {
                return true; // Line segment doesn't touch bsp
            }
#endif
        const CVector localDir = localEnd - localOrigin;

        const CVector* const verts = reinterpret_cast<CVector*>(geo->morph_target->verts);  // It's fine, trust me bro
        for (auto i = geo->triangles_size; i-- > 0;)
        {
            RpTriangle* const tri = &geo->triangles[i];

            // Process the line against the triangle
            CVector hitBary, hitPos;
            if (!localOrigin.IntersectsSegmentTriangle(localDir, verts[tri->verts[0]], verts[tri->verts[1]], verts[tri->verts[2]], &hitPos, &hitBary))
            {
                continue;  // No intersection at all
            }

            // Intersection, check if it's closer than the previous one
            const float hitDistSq = (hitPos - localOrigin).LengthSquared();
            if (c->minHitDistSq > hitDistSq)
            {
                c->minHitDistSq = hitDistSq;
                c->hitGeo = geo;
                c->hitAtomic = a;
                c->hitTri = tri;
                c->hitBary = hitBary;
                c->hitPosOS = localToObjTransform.TransformVector(hitPos);  // Transform back into object space
            }
        }

        return true;
    };

    if (c.entity->m_pRwObject->object.type == 2 /*rpCLUMP*/)
    {
        RpClumpForAllAtomics(c.entity->m_pRwObject, ProcessOneAtomic, &c);
    }
    else
    {  // Object is a single atomic, so process directly
        ProcessOneAtomic(reinterpret_cast<RpAtomic*>(c.entity->m_pRwObject), &c);
    }

    if (ret.valid = c.hitGeo != nullptr)
    {
        // Now, calculate texture UV, etc based on the hit [if we've hit anything at all]
        // Since we have the barycentric coords of the hit, calculating it is easy
        ret.uv = {};

        // Index of the UV set to use
        const int uvSetIdx = 0;

        // Check if texcoords exist (some models only have colored mesh without textures)
        if (c.hitGeo->texcoords[uvSetIdx])
        {
            for (int i = 0; i < 3; i++)
            {
                // Vertex's UV position
                RwTextureCoordinates* const vtxUV = &c.hitGeo->texcoords[uvSetIdx][c.hitTri->verts[i]];

                // Now, just interpolate
                ret.uv += CVector2D{vtxUV->u, vtxUV->v} * c.hitBary[i];
            }
        }
        else
        {
            // No texture coords available, use barycentric coords as UV fallback
            ret.uv = CVector2D{c.hitBary.fX, c.hitBary.fY};
        }

        // Find out material texture name
        // For some reason this is sometimes null
        if (c.hitGeo->materials.materials && c.hitGeo->materials.materials[c.hitTri->materialId])
        {
            RwTexture* const tex = c.hitGeo->materials.materials[c.hitTri->materialId]->texture;
            ret.textureName = tex ? tex->name : nullptr;
        }
        else
        {
            ret.textureName = nullptr;
        }

        RwFrame* const hitFrame = RpAtomicGetFrame(c.hitAtomic);
        ret.frameName = hitFrame ? hitFrame->szName : nullptr;

        // Get hit position in world space
        ret.hitPos = c.entMat.TransformVector(c.hitPosOS);
    }

    return ret;
}

bool CWorldSA::ProcessLineOfSight(const CVector* vecStart, const CVector* vecEnd, CColPoint** colCollision, CEntity** CollisionEntity,
                                  const SLineOfSightFlags flags, SLineOfSightBuildingResult* pBuildingResult, SProcessLineOfSightMaterialInfoResult* outMatInfo)
{
    DWORD dwPadding[100];  // stops the function missbehaving and overwriting the return address
    dwPadding[0] = 0;      // prevent the warning and eventual compiler optimizations from removing it

    CColPointSA*          pColPointSA = new CColPointSA();
    CColPointSAInterface* pColPointSAInterface = pColPointSA->GetInterface();

    // DWORD targetEntity;
    CEntitySAInterface* targetEntity = NULL;
    bool                bReturn = false;

    DWORD dwFunc = FUNC_ProcessLineOfSight;
    // bool bCheckBuildings = true,                 bool bCheckVehicles = true,     bool bCheckPeds = true,
    // bool bCheckObjects = true,                   bool bCheckDummies = true,      bool bSeeThroughStuff = false,
    // bool bIgnoreSomeObjectsForCamera = false,    bool bShootThroughStuff = false
    MemPutFast<BYTE>(VAR_CWorld_bIncludeCarTires, flags.bCheckCarTires);

    // clang-format off
    __asm
    {
        push    flags.bShootThroughStuff
        push    flags.bIgnoreSomeObjectsForCamera
        push    flags.bSeeThroughStuff
        push    flags.bCheckDummies
        push    flags.bCheckObjects
        push    flags.bCheckPeds
        push    flags.bCheckVehicles
        push    flags.bCheckBuildings
        lea     eax, targetEntity
        push    eax
        push    pColPointSAInterface
        push    vecEnd
        push    vecStart
        call    dwFunc
        mov     bReturn, al
        add     esp, 0x30
    }
    // clang-format on

    MemPutFast<BYTE>(VAR_CWorld_bIncludeCarTires, 0);

    // Building info needed?
    if (pBuildingResult)
    {
        CPoolsSA* pPools = ((CPoolsSA*)pGame->GetPools());
        if (pPools)
        {
            if (targetEntity && targetEntity->nType == ENTITY_TYPE_BUILDING)
            {
                pBuildingResult->bValid = true;
                pBuildingResult->usModelID = targetEntity->m_nModelIndex;
                if (targetEntity->m_pLod)
                    pBuildingResult->usLODModelID = targetEntity->m_pLod->m_nModelIndex;
                else
                    pBuildingResult->usLODModelID = 0;

                pBuildingResult->pInterface = targetEntity;
                pBuildingResult->vecPosition = targetEntity->m_transform.m_translate;
                if (targetEntity->matrix)
                {
                    CVector& vecRotation = pBuildingResult->vecRotation;
                    ConvertMatrixToEulerAngles(*targetEntity->matrix, vecRotation.fX, vecRotation.fY, vecRotation.fZ);
                    vecRotation = -vecRotation;
                }
            }
            if (targetEntity && targetEntity->nType == ENTITY_TYPE_OBJECT)
            {
                pBuildingResult->bValid = true;
                pBuildingResult->usModelID = targetEntity->m_nModelIndex;
                if (targetEntity->m_pLod)
                    pBuildingResult->usLODModelID = targetEntity->m_pLod->m_nModelIndex;
                else
                    pBuildingResult->usLODModelID = 0;

                pBuildingResult->pInterface = targetEntity;
                if (targetEntity->matrix)
                {
                    pBuildingResult->vecPosition = targetEntity->matrix->vPos;
                    CVector& vecRotation = pBuildingResult->vecRotation;
                    ConvertMatrixToEulerAngles(*targetEntity->matrix, vecRotation.fX, vecRotation.fY, vecRotation.fZ);
                    vecRotation = -vecRotation;
                }
                else
                    pBuildingResult->vecPosition = targetEntity->m_transform.m_translate;
            }
        }
    }

    if (CollisionEntity)
    {
        CPools* pPools = pGame->GetPools();
        if (pPools)
        {
            if (targetEntity)
            {
                *CollisionEntity = pPools->GetEntity((DWORD*)targetEntity);
            }
        }
    }

    if (outMatInfo)
    {
        outMatInfo->valid = false;
        if (targetEntity)
        {
            // There might not be a texture hit info result as the collision model differs from the mesh itself.
            // This is completely normal as collisions models are meant to be simplified
            // compared to the mesh
            *outMatInfo = ProcessLineAgainstMesh(targetEntity, *vecStart, *vecEnd);
        }
    }

    if (colCollision)
        *colCollision = pColPointSA;
    else
        pColPointSA->Destroy();

    return bReturn;
}

CEntity* CWorldSA::TestSphereAgainstWorld(const CVector& sphereCenter, float radius, CEntity* ignoredEntity, bool checkBuildings, bool checkVehicles,
                                          bool checkPeds, bool checkObjects, bool checkDummies, bool cameraIgnore, STestSphereAgainstWorldResult& result)
{
    auto entity = ((CEntitySAInterface * (__cdecl*)(CVector, float, CEntitySAInterface*, bool, bool, bool, bool, bool, bool))
                       FUNC_CWorld_TestSphereAgainstWorld)(sphereCenter, radius, ignoredEntity ? ignoredEntity->GetInterface() : nullptr, checkBuildings,
                                                           checkVehicles, checkPeds, checkObjects, checkDummies, cameraIgnore);
    if (!entity)
        return nullptr;

    result.collisionDetected = true;
    result.modelID = entity->m_nModelIndex;
    if (entity->matrix)
    {
        result.entityPosition = entity->matrix->vPos;
        ConvertMatrixToEulerAngles(*entity->matrix, result.entityRotation.fX, result.entityRotation.fY, result.entityRotation.fZ);
    }
    else
    {
        result.entityPosition = entity->m_transform.m_translate;
        result.entityRotation.fX = result.entityRotation.fY = 0.0f;
        result.entityRotation.fZ = entity->m_transform.m_heading * (180.0f / std::numbers::pi);
    }
    result.entityRotation = -result.entityRotation;
    result.lodID = entity->m_pLod ? entity->m_pLod->m_nModelIndex : 0;
    result.type = static_cast<eEntityType>(entity->nType);

    return pGame->GetPools()->GetEntity(reinterpret_cast<DWORD*>(entity));
}

void CWorldSA::IgnoreEntity(CEntity* pEntity)
{
    CEntitySA* pEntitySA = dynamic_cast<CEntitySA*>(pEntity);

    if (pEntitySA)
        MemPutFast<DWORD>(VAR_IgnoredEntity, (DWORD)pEntitySA->GetInterface());
    else
        MemPutFast<DWORD>(VAR_IgnoredEntity, 0);
}

float CWorldSA::FindGroundZFor3DPosition(CVector* vecPosition)
{
    DWORD dwFunc = FUNC_FindGroundZFor3DCoord;
    float fReturn = 0;
    float fX = vecPosition->fX;
    float fY = vecPosition->fY;
    float fZ = vecPosition->fZ;
    // clang-format off
    __asm
    {
        push    0
        push    0
        push    fZ
        push    fY
        push    fX
        call    dwFunc
        fstp    fReturn
        add     esp, 0x14
    }
    // clang-format on
    return fReturn;
}

float CWorldSA::FindRoofZFor3DCoord(CVector* pvecPosition, bool* pbOutResult)
{
    auto CWorld_FindRoofZFor3DCoord = (float(__cdecl*)(float, float, float, bool*))0x569750;
    return CWorld_FindRoofZFor3DCoord(pvecPosition->fX, pvecPosition->fY, pvecPosition->fZ, pbOutResult);
}

bool CWorldSA::IsLineOfSightClear(const CVector* vecStart, const CVector* vecEnd, const SLineOfSightFlags flags)
{
    DWORD dwFunc = FUNC_IsLineOfSightClear;
    bool  bReturn = false;
    // bool bCheckBuildings = true, bool bCheckVehicles = true, bool bCheckPeds = true,
    // bool bCheckObjects = true, bool bCheckDummies = true, bool bSeeThroughStuff = false,
    // bool bIgnoreSomeObjectsForCamera = false

    // clang-format off
    __asm
    {
        push    flags.bIgnoreSomeObjectsForCamera
        push    flags.bSeeThroughStuff
        push    flags.bCheckDummies
        push    flags.bCheckObjects
        push    flags.bCheckPeds
        push    flags.bCheckVehicles
        push    flags.bCheckBuildings
        push    vecEnd
        push    vecStart
        call    dwFunc
        mov     bReturn, al
        add     esp, 0x24
    }
    // clang-format on
    return bReturn;
}

bool CWorldSA::HasCollisionBeenLoaded(CVector* vecPosition)
{
    DWORD dwFunc = FUNC_HasCollisionBeenLoaded;
    bool  bRet = false;
    // clang-format off
    __asm
    {
        push    0
        push    vecPosition
        call    dwFunc
        mov     bRet, al
        add     esp, 8
    }
    // clang-format on
    return bRet;
}

DWORD CWorldSA::GetCurrentArea()
{
    return *(DWORD*)VAR_currArea;
}

void CWorldSA::SetCurrentArea(DWORD dwArea)
{
    MemPutFast<DWORD>(VAR_currArea, dwArea);

    DWORD dwFunc = FUNC_RemoveBuildingsNotInArea;
    // clang-format off
    __asm
    {
        push    dwArea
        call    dwFunc
        add     esp, 4
    }
    // clang-format on
}

void CWorldSA::SetJetpackMaxHeight(float fHeight)
{
    MemPut<float>(VAR_fJetpackMaxHeight, fHeight);
}

float CWorldSA::GetJetpackMaxHeight()
{
    return *(float*)(VAR_fJetpackMaxHeight);
}

void CWorldSA::SetAircraftMaxHeight(float fHeight)
{
    g_pCore->GetMultiplayer()->SetAircraftMaxHeight(fHeight);
}

float CWorldSA::GetAircraftMaxHeight()
{
    return g_pCore->GetMultiplayer()->GetAircraftMaxHeight();
}

void CWorldSA::SetAircraftMaxVelocity(float fVelocity)
{
    g_pCore->GetMultiplayer()->SetAircraftMaxVelocity(fVelocity);
}

float CWorldSA::GetAircraftMaxVelocity()
{
    return g_pCore->GetMultiplayer()->GetAircraftMaxVelocity();
}

void CWorldSA::SetOcclusionsEnabled(bool bEnabled)
{
    if (!bEnabled)
    {
        MemPut<BYTE>(FUNC_COcclusion_ProcessBeforeRendering, 0xC3);  // retn
        MemPutFast<int>(VAR_COcclusion_NumActiveOccluders, 0);
        MemCpy((void*)CALL_CCullZones_FindTunnelAttributesForCoors, "\xB8\x80\x28\x00\x00", 5);  // mov eax, 0x2880
    }
    else
    {
        MemPut<BYTE>(FUNC_COcclusion_ProcessBeforeRendering, 0x51);                              // Standard value
        MemCpy((void*)CALL_CCullZones_FindTunnelAttributesForCoors, "\xE8\xDE\x82\x1D\x00", 5);  // call 0x72D9F0
    }
}

bool CWorldSA::GetOcclusionsEnabled()
{
    if (*(BYTE*)FUNC_COcclusion_ProcessBeforeRendering == 0x51)  // Is standard value ?
        return true;
    return false;
}

namespace
{
    using COcclusion_AddOne_t = void(__cdecl*)(float fCentreX, float fCentreY, float fCentreZ, float fSizeX, float fSizeY, float fSizeZ, float fRotZ,
                                               float fRotY, float fRotX, int iFlag, char cInterior);

    constexpr float OCCLUDER_MAX_COORD = 8000.0f;
    constexpr float OCCLUDER_MIN_SIZE = 1.0f;

    constexpr float OCCLUDER_POSITION_TOLERANCE = 0.26f;

    constexpr float OCCLUDER_ANGLE_STEP = 360.0f / 256.0f;

    float WrapOccluderAngle(float fDegrees)
    {
        if (fDegrees >= 0.0f && fDegrees < 360.0f)
            return fDegrees;

        fDegrees = std::fmod(fDegrees, 360.0f);
        return fDegrees < 0.0f ? std::fmod(fDegrees + 360.0f, 360.0f) : fDegrees;
    }

    bool IsFiniteVector(const CVector& vec)
    {
        return std::isfinite(vec.fX) && std::isfinite(vec.fY) && std::isfinite(vec.fZ);
    }

    bool IsOccluderGeometryValid(const CVector& vecPosition, const CVector& vecSize, const CVector& vecRotation)
    {
        if (!IsFiniteVector(vecPosition) || !IsFiniteVector(vecSize) || !IsFiniteVector(vecRotation))
            return false;

        if (std::fabs(vecPosition.fX) > OCCLUDER_MAX_COORD || std::fabs(vecPosition.fY) > OCCLUDER_MAX_COORD || std::fabs(vecPosition.fZ) > OCCLUDER_MAX_COORD)
            return false;

        if (vecSize.fX < 0.0f || vecSize.fY < 0.0f || vecSize.fZ < 0.0f)
            return false;

        const int iFlatSides = (vecSize.fX < OCCLUDER_MIN_SIZE) + (vecSize.fY < OCCLUDER_MIN_SIZE) + (vecSize.fZ < OCCLUDER_MIN_SIZE);
        if (iFlatSides > 1)
            return false;

        if (vecSize.fX > OCCLUDER_MAX_COORD || vecSize.fY > OCCLUDER_MAX_COORD || vecSize.fZ > OCCLUDER_MAX_COORD)
            return false;

        return true;
    }

    CVector ObjectToOccluderRotation(const CVector& vecRotation)
    {
        if (vecRotation.fX == 0.0f && vecRotation.fY == 0.0f)
            return vecRotation;

        constexpr double dRadian = std::numbers::pi / 180.0;
        const double     dSinX = std::sin(vecRotation.fX * dRadian);
        const double     dCosX = std::cos(vecRotation.fX * dRadian);
        const double     dSinY = std::sin(vecRotation.fY * dRadian);
        const double     dCosY = std::cos(vecRotation.fY * dRadian);
        const double     dSinZ = std::sin(vecRotation.fZ * dRadian);
        const double     dCosZ = std::cos(vecRotation.fZ * dRadian);

        const double dX = std::asin(std::clamp(dCosZ * dSinX * dCosY - dSinZ * dSinY, -1.0, 1.0));
        const double dY = std::atan2(dCosZ * dSinY + dSinZ * dSinX * dCosY, dCosX * dCosY);
        const double dZ = std::atan2(dSinZ * dCosY + dCosZ * dSinX * dSinY, dCosZ * dCosX);
        return CVector(static_cast<float>(dX / dRadian), static_cast<float>(dY / dRadian), static_cast<float>(dZ / dRadian));
    }

    CVector WrapOccluderRotation(const CVector& vecRotation)
    {
        return CVector(WrapOccluderAngle(vecRotation.fX), WrapOccluderAngle(vecRotation.fY), WrapOccluderAngle(vecRotation.fZ));
    }

    CVector OccluderToObjectRotation(const CVector& vecRotation)
    {
        return WrapOccluderRotation(-ObjectToOccluderRotation(-vecRotation));
    }

    void AddOccluderEntry(const CVector& vecPosition, const CVector& vecSize, const CVector& vecRotation, bool bInterior)
    {
        const CVector vecAngles = WrapOccluderRotation(ObjectToOccluderRotation(vecRotation)) +
                                  CVector(OCCLUDER_ANGLE_STEP / 2.0f, OCCLUDER_ANGLE_STEP / 2.0f, OCCLUDER_ANGLE_STEP / 2.0f);
        const auto pfnAddOne = (COcclusion_AddOne_t)FUNC_COcclusion_AddOne;
        pfnAddOne(vecPosition.fX, vecPosition.fY, vecPosition.fZ, vecSize.fX, vecSize.fY, vecSize.fZ, vecAngles.fZ, vecAngles.fY, vecAngles.fX, 0,
                  bInterior ? 1 : 0);
    }

    void DecodeOccluder(const std::uint8_t* pBytes, CVector& vecPosition, CVector& vecSize, CVector& vecRotation)
    {
        const auto* pWords = reinterpret_cast<const std::int16_t*>(pBytes);

        vecPosition = CVector(pWords[0] * 0.25f, pWords[1] * 0.25f, pWords[2] * 0.25f);
        vecSize = CVector(pWords[4] * 0.25f, pWords[3] * 0.25f, pWords[5] * 0.25f);
        vecRotation =
            OccluderToObjectRotation(CVector(pBytes[0x0E] * OCCLUDER_ANGLE_STEP, pBytes[0x0D] * OCCLUDER_ANGLE_STEP, pBytes[0x0C] * OCCLUDER_ANGLE_STEP));
    }
}  // namespace

void CWorldSA::CaptureOccluderBaseline()
{
    if (m_bOccluderBaselineTaken)
        return;

    const uint uiCount = std::min<uint>(*(uint*)VAR_COcclusion_NumOccluders, COCCLUSION_MAX_OCCLUDERS);
    const uint uiInteriorCount = std::min<uint>(*(uint*)VAR_COcclusion_NumInteriorOccluders, COCCLUSION_MAX_INTERIOR_OCCLUDERS);

    m_VanillaOccluders.reserve(uiCount + uiInteriorCount);
    for (uint i = 0; i < uiCount; i++)
    {
        SVanillaOccluder occluder;
        occluder.uiId = m_uiNextOccluderId++;
        occluder.uiSlot = i;
        occluder.bInterior = false;
        MemCpyFast(occluder.aBytes, (void*)(ARRAY_COcclusion_Occluders + i * COCCLUSION_ENTRY_SIZE), COCCLUSION_ENTRY_SIZE);
        m_VanillaOccluders.push_back(occluder);
    }

    for (uint i = 0; i < uiInteriorCount; i++)
    {
        SVanillaOccluder occluder;
        occluder.uiId = m_uiNextOccluderId++;
        occluder.uiSlot = i;
        occluder.bInterior = true;
        MemCpyFast(occluder.aBytes, (void*)(ARRAY_COcclusion_InteriorOccluders + i * COCCLUSION_ENTRY_SIZE), COCCLUSION_ENTRY_SIZE);
        m_VanillaOccluders.push_back(occluder);
    }

    m_bOccluderBaselineTaken = true;
}

void CWorldSA::RebuildOccluders()
{
    CaptureOccluderBaseline();

    ((void(__cdecl*)())FUNC_COcclusion_Init)();

    uint uiBudget[2] = {COCCLUSION_MAX_OCCLUDERS, COCCLUSION_MAX_INTERIOR_OCCLUDERS};
    for (const SScriptedOccluder& occluder : m_ScriptedOccluders)
    {
        uint& uiRoom = uiBudget[occluder.bInterior ? 1 : 0];
        if (uiRoom > 0)
            uiRoom--;
    }

    for (SVanillaOccluder& occluder : m_VanillaOccluders)
    {
        occluder.bActive = false;
        occluder.uiSlot = OCCLUDER_SLOT_NONE;

        if (!occluder.setDisabledBy.empty())
            continue;

        uint& uiRoom = uiBudget[occluder.bInterior ? 1 : 0];
        if (uiRoom == 0)
            continue;

        const DWORD dwCountAddress = occluder.bInterior ? VAR_COcclusion_NumInteriorOccluders : VAR_COcclusion_NumOccluders;
        const DWORD dwArrayAddress = occluder.bInterior ? ARRAY_COcclusion_InteriorOccluders : ARRAY_COcclusion_Occluders;
        const uint  uiIndex = *(uint*)dwCountAddress;

        if (occluder.bEdited)
            AddOccluderEntry(occluder.vecEditPosition, occluder.vecEditSize, occluder.vecEditRotation, occluder.bInterior);
        else
            AddOccluderEntry(CVector(), CVector(1.0f, 1.0f, 1.0f), CVector(), occluder.bInterior);

        if (*(uint*)dwCountAddress != uiIndex + 1)
            continue;

        uiRoom--;
        occluder.bActive = true;
        occluder.uiSlot = uiIndex;

        if (occluder.bEdited)
            continue;

        MemCpyFast((void*)(dwArrayAddress + uiIndex * COCCLUSION_ENTRY_SIZE), occluder.aBytes, COCCLUSION_ENTRY_SIZE);
    }

    for (SScriptedOccluder& occluder : m_ScriptedOccluders)
    {
        const DWORD dwCountAddress = occluder.bInterior ? VAR_COcclusion_NumInteriorOccluders : VAR_COcclusion_NumOccluders;
        const uint  uiIndex = *(uint*)dwCountAddress;

        AddOccluderEntry(occluder.vecPosition, occluder.vecSize, occluder.vecRotation, occluder.bInterior);

        occluder.uiSlot = (*(uint*)dwCountAddress == uiIndex + 1) ? uiIndex : OCCLUDER_SLOT_NONE;
    }

    RelinkOccluders();
}

void CWorldSA::RelinkOccluders()
{
    const uint uiCount = *(uint*)VAR_COcclusion_NumOccluders;
    for (uint i = 0; i < uiCount; i++)
    {
        const DWORD dwLink = ARRAY_COcclusion_Occluders + i * COCCLUSION_ENTRY_SIZE + 0x10;
        MemPutFast<std::uint16_t>(dwLink, (*(std::uint16_t*)dwLink & 0x8000) | ((i - 1) & 0x7FFF));
    }

    MemPutFast<std::uint16_t>(VAR_COcclusion_FarList, 0xFFFF);
    MemPutFast<std::uint16_t>(VAR_COcclusion_NearList, uiCount - 1);
    MemPutFast<std::uint16_t>(VAR_COcclusion_FarListWalk, 0xFFFF);
    MemPutFast<std::uint16_t>(VAR_COcclusion_FarListWalkPrevious, 0xFFFF);
}

uint CWorldSA::CountEnabledVanillaOccluders(bool bInterior) const
{
    return std::count_if(m_VanillaOccluders.begin(), m_VanillaOccluders.end(),
                         [bInterior](const SVanillaOccluder& occluder) { return occluder.bInterior == bInterior && occluder.setDisabledBy.empty(); });
}

uint CWorldSA::CountScriptedOccluders(bool bInterior) const
{
    return std::count_if(m_ScriptedOccluders.begin(), m_ScriptedOccluders.end(),
                         [bInterior](const SScriptedOccluder& occluder) { return occluder.bInterior == bInterior; });
}

uint CWorldSA::GetOccluderPoolMax(bool bInterior)
{
    return bInterior ? COCCLUSION_MAX_INTERIOR_OCCLUDERS : COCCLUSION_MAX_OCCLUDERS;
}

bool CWorldSA::IsOccluderPoolFull(bool bInterior) const
{
    return CountEnabledVanillaOccluders(bInterior) + CountScriptedOccluders(bInterior) >= GetOccluderPoolMax(bInterior);
}

void CWorldSA::GetOccluderCapacity(bool bInterior, uint& uiOutUsed, uint& uiOutFree)
{
    CaptureOccluderBaseline();

    const uint uiMax = GetOccluderPoolMax(bInterior);

    uiOutUsed = CountScriptedOccluders(bInterior);

    const uint uiTaken = CountEnabledVanillaOccluders(bInterior) + uiOutUsed;
    uiOutFree = uiMax > uiTaken ? uiMax - uiTaken : 0;
}

void CWorldSA::GetOccluders(bool bInterior, std::vector<SOccluderInfo>& outList)
{
    CaptureOccluderBaseline();

    for (const SVanillaOccluder& occluder : m_VanillaOccluders)
    {
        if (occluder.bInterior != bInterior)
            continue;

        SOccluderInfo info;
        info.uiId = occluder.uiId;
        if (occluder.bEdited)
        {
            info.vecPosition = occluder.vecEditPosition;
            info.vecSize = occluder.vecEditSize;
            info.vecRotation = occluder.vecEditRotation;
        }
        else
        {
            DecodeOccluder(occluder.aBytes, info.vecPosition, info.vecSize, info.vecRotation);
        }
        info.bInterior = bInterior;
        info.bEnabled = occluder.setDisabledBy.empty();
        info.bActive = occluder.bActive;
        info.bScripted = false;
        outList.push_back(info);
    }

    for (const SScriptedOccluder& occluder : m_ScriptedOccluders)
    {
        if (occluder.bInterior != bInterior)
            continue;

        SOccluderInfo info;
        info.uiId = occluder.uiId;
        info.vecPosition = occluder.vecPosition;
        info.vecSize = occluder.vecSize;
        info.vecRotation = occluder.vecRotation;
        info.bInterior = bInterior;
        info.bEnabled = true;
        info.bActive = true;
        info.bScripted = true;
        outList.push_back(info);
    }
}

bool CWorldSA::AddOccluder(const CVector& vecPosition, const CVector& vecSize, const CVector& vecRotation, bool bInterior, void* pChangeSource, uint& uiOutId)
{
    if (!pChangeSource)
        return false;

    if (!IsOccluderGeometryValid(vecPosition, vecSize, vecRotation))
        return false;

    uint uiUsed, uiFree;
    GetOccluderCapacity(bInterior, uiUsed, uiFree);
    if (uiFree == 0)
        return false;

    SScriptedOccluder occluder;
    occluder.uiId = m_uiNextOccluderId++;
    occluder.vecPosition = vecPosition;
    occluder.vecSize = vecSize;
    occluder.vecRotation = WrapOccluderRotation(vecRotation);
    occluder.bInterior = bInterior;
    occluder.pChangeSource = pChangeSource;
    m_ScriptedOccluders.push_back(occluder);

    const DWORD dwCountAddress = bInterior ? VAR_COcclusion_NumInteriorOccluders : VAR_COcclusion_NumOccluders;
    const uint  uiCountBefore = *(uint*)dwCountAddress;
    AddOccluderEntry(occluder.vecPosition, occluder.vecSize, occluder.vecRotation, occluder.bInterior);
    if (!bInterior)
        RelinkOccluders();

    if (*(uint*)dwCountAddress != uiCountBefore + 1)
    {
        m_ScriptedOccluders.pop_back();
        return false;
    }
    m_ScriptedOccluders.back().uiSlot = uiCountBefore;

    uiOutId = occluder.uiId;
    return true;
}

bool CWorldSA::WriteOccluderInPlace(uint uiSlot, bool bInterior, const CVector& vecHeldPosition, const CVector& vecPosition, const CVector& vecSize,
                                    const CVector& vecRotation)
{
    const DWORD dwCountAddress = bInterior ? VAR_COcclusion_NumInteriorOccluders : VAR_COcclusion_NumOccluders;
    const DWORD dwArrayAddress = bInterior ? ARRAY_COcclusion_InteriorOccluders : ARRAY_COcclusion_Occluders;

    const uint uiCount = *(uint*)dwCountAddress;
    if (uiSlot >= uiCount)
        return false;

    const DWORD   dwTarget = dwArrayAddress + uiSlot * COCCLUSION_ENTRY_SIZE;
    const auto*   pWords = reinterpret_cast<const std::int16_t*>(dwTarget);
    const CVector vecSlotPosition(pWords[0] * 0.25f, pWords[1] * 0.25f, pWords[2] * 0.25f);

    const CVector vecDrift = vecSlotPosition - vecHeldPosition;
    if (std::fabs(vecDrift.fX) > OCCLUDER_POSITION_TOLERANCE || std::fabs(vecDrift.fY) > OCCLUDER_POSITION_TOLERANCE ||
        std::fabs(vecDrift.fZ) > OCCLUDER_POSITION_TOLERANCE)
        return false;

    MemPutFast<uint>(dwCountAddress, uiSlot);
    AddOccluderEntry(vecPosition, vecSize, vecRotation, bInterior);
    MemPutFast<uint>(dwCountAddress, uiCount);

    if (!bInterior)
        RelinkOccluders();
    return true;
}

bool CWorldSA::SetOccluder(uint uiId, const CVector& vecPosition, const CVector& vecSize, const CVector& vecRotation, void* pChangeSource)
{
    if (!pChangeSource)
        return false;

    if (!IsOccluderGeometryValid(vecPosition, vecSize, vecRotation))
        return false;

    const auto iter =
        std::find_if(m_ScriptedOccluders.begin(), m_ScriptedOccluders.end(), [uiId](const SScriptedOccluder& occluder) { return occluder.uiId == uiId; });
    if (iter == m_ScriptedOccluders.end())
        return SetVanillaOccluder(uiId, vecPosition, vecSize, vecRotation, pChangeSource);

    if (iter->pChangeSource != pChangeSource)
        return false;

    const CVector vecWrapped = WrapOccluderRotation(vecRotation);
    const bool    bInPlace = WriteOccluderInPlace(iter->uiSlot, iter->bInterior, iter->vecPosition, vecPosition, vecSize, vecWrapped);

    iter->vecPosition = vecPosition;
    iter->vecSize = vecSize;
    iter->vecRotation = vecWrapped;

    if (!bInPlace)
        RebuildOccluders();

    return true;
}

CVector CWorldSA::GetVanillaOccluderCentre(const SVanillaOccluder& occluder)
{
    if (occluder.bEdited)
        return occluder.vecEditPosition;

    CVector vecCentre, vecSize, vecRotation;
    DecodeOccluder(occluder.aBytes, vecCentre, vecSize, vecRotation);
    return vecCentre;
}

bool CWorldSA::SetVanillaOccluder(uint uiId, const CVector& vecPosition, const CVector& vecSize, const CVector& vecRotation, void* pChangeSource)
{
    CaptureOccluderBaseline();

    const auto vanilla =
        std::find_if(m_VanillaOccluders.begin(), m_VanillaOccluders.end(), [uiId](const SVanillaOccluder& occluder) { return occluder.uiId == uiId; });
    if (vanilla == m_VanillaOccluders.end())
        return false;

    if (vanilla->bEdited && vanilla->pEditSource != pChangeSource)
        return false;

    const CVector vecWrapped = WrapOccluderRotation(vecRotation);

    const bool bWritten =
        !vanilla->bActive || WriteOccluderInPlace(vanilla->uiSlot, vanilla->bInterior, GetVanillaOccluderCentre(*vanilla), vecPosition, vecSize, vecWrapped);

    vanilla->bEdited = true;
    vanilla->pEditSource = pChangeSource;
    vanilla->vecEditPosition = vecPosition;
    vanilla->vecEditSize = vecSize;
    vanilla->vecEditRotation = vecWrapped;

    if (!bWritten)
        RebuildOccluders();

    return true;
}

bool CWorldSA::RemoveOccluder(uint uiId, void* pChangeSource)
{
    if (!pChangeSource)
        return false;

    const auto iter =
        std::find_if(m_ScriptedOccluders.begin(), m_ScriptedOccluders.end(), [uiId](const SScriptedOccluder& occluder) { return occluder.uiId == uiId; });
    if (iter != m_ScriptedOccluders.end())
    {
        if (iter->pChangeSource != pChangeSource)
            return false;

        m_ScriptedOccluders.erase(iter);
        RebuildOccluders();
        return true;
    }

    CaptureOccluderBaseline();

    const auto vanilla =
        std::find_if(m_VanillaOccluders.begin(), m_VanillaOccluders.end(), [uiId](const SVanillaOccluder& occluder) { return occluder.uiId == uiId; });
    if (vanilla == m_VanillaOccluders.end())
        return false;

    if (!vanilla->setDisabledBy.insert(pChangeSource).second)
        return false;

    if (vanilla->setDisabledBy.size() == 1)
        RebuildOccluders();

    return true;
}

bool CWorldSA::RestoreOccluder(uint uiId, void* pChangeSource)
{
    if (!pChangeSource)
        return false;

    CaptureOccluderBaseline();

    const auto vanilla =
        std::find_if(m_VanillaOccluders.begin(), m_VanillaOccluders.end(), [uiId](const SVanillaOccluder& occluder) { return occluder.uiId == uiId; });
    if (vanilla == m_VanillaOccluders.end())
        return false;

    if (WouldReEnable(*vanilla, pChangeSource) && IsOccluderPoolFull(vanilla->bInterior))
        return false;

    bool bDropped = false;
    if (vanilla->bEdited && vanilla->pEditSource == pChangeSource)
    {
        vanilla->bEdited = false;
        vanilla->pEditSource = nullptr;
        bDropped = true;
    }

    if (vanilla->setDisabledBy.erase(pChangeSource) == 0 && !bDropped)
        return false;

    if (bDropped || vanilla->setDisabledBy.empty())
        RebuildOccluders();

    return true;
}

uint CWorldSA::RemoveOccludersInRadius(const CVector& vecPosition, float fRadius, bool bInterior, void* pChangeSource)
{
    if (!pChangeSource)
        return 0;

    CaptureOccluderBaseline();

    uint uiCount = 0;
    bool bNeedsRebuild = false;
    for (SVanillaOccluder& occluder : m_VanillaOccluders)
    {
        if (occluder.bInterior != bInterior)
            continue;

        if ((GetVanillaOccluderCentre(occluder) - vecPosition).Length() > fRadius)
            continue;

        if (!occluder.setDisabledBy.insert(pChangeSource).second)
            continue;

        bNeedsRebuild = bNeedsRebuild || occluder.setDisabledBy.size() == 1;
        uiCount++;
    }

    if (bNeedsRebuild)
        RebuildOccluders();

    return uiCount;
}

uint CWorldSA::RestoreOccludersInRadius(const CVector& vecPosition, float fRadius, bool bInterior, void* pChangeSource)
{
    if (!pChangeSource)
        return 0;

    CaptureOccluderBaseline();

    const uint uiMax = GetOccluderPoolMax(bInterior);
    uint       uiTaken = CountEnabledVanillaOccluders(bInterior) + CountScriptedOccluders(bInterior);

    uint uiCount = 0;
    bool bNeedsRebuild = false;
    for (SVanillaOccluder& occluder : m_VanillaOccluders)
    {
        if (occluder.bInterior != bInterior)
            continue;

        CVector vecLoadedCentre, vecLoadedSize, vecLoadedRotation;
        DecodeOccluder(occluder.aBytes, vecLoadedCentre, vecLoadedSize, vecLoadedRotation);
        if ((vecLoadedCentre - vecPosition).Length() > fRadius && (GetVanillaOccluderCentre(occluder) - vecPosition).Length() > fRadius)
            continue;

        const bool bWouldReEnable = WouldReEnable(occluder, pChangeSource);
        if (bWouldReEnable && uiTaken >= uiMax)
            continue;

        bool bDropped = false;
        if (occluder.bEdited && occluder.pEditSource == pChangeSource)
        {
            occluder.bEdited = false;
            occluder.pEditSource = nullptr;
            bDropped = true;
            bNeedsRebuild = true;
        }

        if (occluder.setDisabledBy.erase(pChangeSource) == 0 && !bDropped)
            continue;

        uiCount++;
        if (bWouldReEnable)
        {
            uiTaken++;
            bNeedsRebuild = true;
        }
    }

    if (bNeedsRebuild)
        RebuildOccluders();

    return uiCount;
}

void CWorldSA::UndoOccluderChanges(void* pChangeSource)
{
    bool bChanged = false;

    if (pChangeSource)
    {
        const size_t sizeBefore = m_ScriptedOccluders.size();
        m_ScriptedOccluders.erase(std::remove_if(m_ScriptedOccluders.begin(), m_ScriptedOccluders.end(),
                                                 [pChangeSource](const SScriptedOccluder& occluder) { return occluder.pChangeSource == pChangeSource; }),
                                  m_ScriptedOccluders.end());
        bChanged = m_ScriptedOccluders.size() != sizeBefore;

        for (SVanillaOccluder& occluder : m_VanillaOccluders)
        {
            if (occluder.setDisabledBy.erase(pChangeSource) != 0 && occluder.setDisabledBy.empty())
                bChanged = true;

            if (occluder.bEdited && occluder.pEditSource == pChangeSource)
            {
                occluder.bEdited = false;
                occluder.pEditSource = nullptr;
                bChanged = true;
            }
        }
    }
    else
    {
        bChanged = !m_ScriptedOccluders.empty();
        m_ScriptedOccluders.clear();

        for (SVanillaOccluder& occluder : m_VanillaOccluders)
        {
            if (!occluder.setDisabledBy.empty())
            {
                occluder.setDisabledBy.clear();
                bChanged = true;
            }

            if (occluder.bEdited)
            {
                occluder.bEdited = false;
                occluder.pEditSource = nullptr;
                bChanged = true;
            }
        }
    }

    if (bChanged)
        RebuildOccluders();
}

void CWorldSA::FindWorldPositionForRailTrackPosition(float fRailTrackPosition, int iTrackId, CVector* pOutVecPosition)
{
    DWORD dwFunc = FUNC_CWorld_FindPositionForTrackPosition;  // __cdecl

    // clang-format off
    __asm
    {
        push pOutVecPosition
        push iTrackId
        push fRailTrackPosition
        call dwFunc
        add  esp, 3*4
    }
    // clang-format on
}

int CWorldSA::FindClosestRailTrackNode(const CVector& vecPosition, uchar& ucOutTrackId, float& fOutRailDistance)
{
    // Original function @ 0x6F7550
    int           iNodeId = -1;
    float         fMinDistance = 99999.898f;
    int*          aNumTrackNodes = (int*)ARRAY_NumRailTrackNodes;
    SRailNodeSA** aTrackNodes = (SRailNodeSA**)ARRAY_RailTrackNodePointers;
    uchar         ucDesiredTrackId = ucOutTrackId;

    if (ucDesiredTrackId >= NUM_RAILTRACKS)
        ucDesiredTrackId = 0xFF;

    for (uchar ucTrackId = 0; ucTrackId < NUM_RAILTRACKS; ++ucTrackId)
    {
        if ((ucDesiredTrackId == 0xFF || ucTrackId == ucDesiredTrackId) && aNumTrackNodes[ucTrackId] > 0)
        {
            for (int i = 0; i < aNumTrackNodes[ucTrackId]; ++i)
            {
                SRailNodeSA& railNode = aTrackNodes[ucTrackId][i];

                float fDistance = sqrtf(powf(vecPosition.fZ - railNode.sZ * 0.125f, 2) + powf(vecPosition.fY - railNode.sY * 0.125f, 2) +
                                        powf(vecPosition.fX - railNode.sX * 0.125f, 2));
                if (fDistance < fMinDistance)
                {
                    fMinDistance = fDistance;
                    iNodeId = i;
                    ucOutTrackId = ucTrackId;
                }
            }
        }
    }

    // Read rail distance
    if (iNodeId != -1)
    {
        fOutRailDistance = aTrackNodes[ucOutTrackId][iNodeId].sRailDistance * 3.33333334f;
    }

    return iNodeId;
}

bool CWorldSA::CalculateImpactPosition(const CVector& vecInputStart, CVector& vecInputEnd)
{
    // get our position
    CVector vecStart = vecInputStart;
    // get our end position by projecting forward a few velocities more
    CVector vecEnd = vecInputEnd;
    // grab the difference between our reported and actual end position
    CVector diff = vecEnd - vecStart;
    // normalize our difference
    diff.Normalize();
    // project forward another unit
    vecEnd = vecEnd + diff * 1;
    // create a variable to store our collision data
    CColPoint* pColPoint;
    // create a variable to store our collision entity
    CEntity* pCollisionEntity;

    // flags
    SLineOfSightFlags flags;
    flags.bCheckCarTires = false;
    flags.bIgnoreSomeObjectsForCamera = true;
    flags.bCheckBuildings = true;
    flags.bCheckPeds = true;
    flags.bCheckObjects = true;
    flags.bCheckDummies = true;

    // Include dead peds
    MemPutFast<DWORD>(0xB7CD71, 1);

    SLineOfSightBuildingResult result;
    // process forward another 1 unit
    if (ProcessLineOfSight(&vecStart, &vecEnd, &pColPoint, &pCollisionEntity, flags, &result))
    {
        // set our collision position
        vecInputEnd = pColPoint->GetPosition();

        // destroy our colshape
        pColPoint->Destroy();

        // reset include dead peds
        MemPutFast<DWORD>(0xB7CD71, 0);
        return true;
    }
    // Include dead peds
    MemPutFast<DWORD>(0xB7CD71, 0);
    return false;
}

namespace
{
    const unsigned char aOriginalSurfaceInfo[2292] = {
        0x00, 0x00, 0xc0, 0x40, 0x66, 0x66, 0x66, 0x40, 0x00, 0x00, 0x90, 0x40, 0xcd, 0xcc, 0x4c, 0x40, 0x00, 0x00, 0x40, 0x40, 0x33, 0x33, 0x33, 0x40, 0x66,
        0x66, 0x66, 0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0x60, 0x40, 0x00, 0x00, 0x80, 0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00,
        0x90, 0x40, 0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0xc0, 0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c,
        0x40, 0x00, 0x00, 0x60, 0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x40, 0x40,
        0x00, 0x00, 0x80, 0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x33, 0x33, 0x33, 0x40, 0x00,
        0x00, 0x00, 0x40, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x3f, 0x0a, 0xe7, 0x00, 0x00, 0x22, 0x01,
        0x00, 0x00, 0x40, 0x06, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x22, 0x01, 0x20, 0x48, 0x40, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x80,
        0x08, 0x40, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x00, 0x09, 0xc0, 0x06, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x22, 0x01, 0x60, 0x48,
        0x00, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x00, 0x08, 0x00, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x23, 0x09, 0x80, 0xc1, 0x04,
        0x22, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x22, 0x01, 0x80, 0x48, 0x00, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x00, 0x00, 0x00, 0x06,
        0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x02, 0x82, 0x0a, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x02, 0x82, 0x0a, 0x00,
        0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x82, 0x82, 0x02, 0x02, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x02, 0x82, 0x0a, 0x00, 0x00,
        0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x02, 0x82, 0x0a, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x82, 0x82, 0x02, 0x02, 0x00, 0x0a,
        0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x02, 0x02, 0x0a, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0a, 0x80, 0x02, 0x02, 0x0a, 0x00, 0x00, 0x0a, 0x28,
        0x00, 0x00, 0x03, 0x0a, 0x04, 0x02, 0x00, 0x08, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x23, 0x01, 0x84, 0x01, 0x00, 0x04, 0x00, 0x00, 0x0a, 0xd8, 0x00,
        0x00, 0x03, 0x0a, 0x80, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x03, 0x0a, 0x80, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00,
        0x02, 0x02, 0x00, 0x81, 0x00, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x21, 0x02, 0x00, 0x81, 0x80, 0x06, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x03,
        0x0b, 0x00, 0x01, 0x00, 0x0a, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x0c, 0x0a, 0x00, 0x81, 0x08, 0x02, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x29, 0x02,
        0x00, 0x81, 0x08, 0x22, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x02, 0x80, 0x80, 0x10, 0x22, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x02, 0x00,
        0xc0, 0x10, 0x22, 0x00, 0x00, 0x0a, 0x32, 0x00, 0x00, 0x14, 0x4a, 0x00, 0xa0, 0xa0, 0x12, 0x00, 0x00, 0x0a, 0x32, 0x00, 0x00, 0x14, 0x4a, 0x00, 0xa0,
        0xa0, 0x12, 0x00, 0x00, 0x0a, 0x32, 0x00, 0x00, 0x12, 0x0a, 0x00, 0xa0, 0xa0, 0x12, 0x00, 0x00, 0x0a, 0x32, 0x00, 0x00, 0x14, 0x4a, 0x00, 0xa0, 0xa0,
        0x12, 0x00, 0x00, 0x0a, 0x32, 0x00, 0x00, 0x14, 0x4a, 0x00, 0xa0, 0xa0, 0x12, 0x00, 0x00, 0x0a, 0x32, 0x00, 0x00, 0x14, 0x4a, 0x02, 0xa0, 0x20, 0x12,
        0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x02, 0x01, 0x02, 0x48, 0x00, 0x12, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x21, 0x01, 0x00, 0x49, 0x00, 0x06, 0x00,
        0x00, 0x0a, 0x00, 0x00, 0x00, 0x21, 0x01, 0x00, 0x01, 0x00, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x21, 0x01, 0x00, 0x01, 0x00, 0x06, 0x00, 0x00,
        0x0a, 0x00, 0x00, 0x00, 0x05, 0x8a, 0x00, 0x01, 0x01, 0x82, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x05, 0x8a, 0x01, 0x01, 0x01, 0x82, 0x00, 0x00, 0x0a,
        0x00, 0x00, 0x00, 0x03, 0x0a, 0x80, 0x80, 0x80, 0x02, 0x02, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x0a, 0x80, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x0a, 0xe7,
        0x00, 0x00, 0x02, 0x03, 0x00, 0x02, 0x00, 0x42, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x02, 0x03, 0x00, 0x02, 0x00, 0x42, 0x00, 0x00, 0x0a, 0x00, 0x00,
        0x00, 0x02, 0x03, 0x00, 0x02, 0x00, 0x42, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x11, 0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x0a, 0x00, 0x00, 0x00,
        0x21, 0x11, 0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x21, 0x11, 0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x21,
        0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x31, 0x00,
        0x00, 0x00, 0x00, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00,
        0x00, 0x02, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x31, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00,
        0x02, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x02,
        0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01,
        0x00, 0x0a, 0xe7, 0x00, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
        0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x0a,
        0x00, 0x00, 0x00, 0x21, 0x01, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x21, 0x31, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0a, 0xd8,
        0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0a, 0xe7, 0x00,
        0x00, 0x21, 0x11, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00,
        0x21, 0x0c, 0x00, 0x10, 0x00, 0x12, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x21, 0x03, 0x00, 0x10, 0x00, 0x42, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02,
        0x03, 0x10, 0x00, 0x00, 0x42, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x14, 0x42, 0x00, 0xa0, 0xa0, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x14, 0x42,
        0x80, 0xa0, 0xa0, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x14, 0x42, 0x00, 0xa0, 0xa0, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x14, 0x42, 0x00,
        0xa0, 0xa0, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x14, 0x42, 0x00, 0xa0, 0x20, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x14, 0x42, 0x02, 0xa0,
        0x20, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x00, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x00, 0x82,
        0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x00, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x04, 0x80, 0x00, 0x88, 0x07,
        0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x04, 0x80, 0x00, 0x88, 0x07, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x23, 0x04, 0x80, 0x00, 0x08, 0x07, 0x00,
        0x00, 0x0a, 0x00, 0x00, 0x00, 0x23, 0x04, 0x80, 0x00, 0x84, 0x07, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x04, 0x00, 0x00, 0x08, 0x03, 0x02, 0x00,
        0x0a, 0x00, 0x00, 0x00, 0x01, 0x04, 0x00, 0x00, 0x08, 0x07, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x0a,
        0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00,
        0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00,
        0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00,
        0x12, 0xca, 0x00, 0x00, 0x21, 0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x12, 0xca, 0x00, 0x00, 0x21, 0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x12,
        0xca, 0x00, 0x00, 0x21, 0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x12, 0xca, 0x00, 0x00, 0x21, 0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x12, 0xca,
        0x00, 0x00, 0x21, 0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x23, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00,
        0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x03, 0x04, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00,
        0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00,
        0x03, 0x04, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x03, 0x04, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43,
        0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x23, 0x01, 0x00, 0x80, 0x00, 0x23, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x80, 0x00, 0x0b, 0x00,
        0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x80, 0x02, 0x03, 0x02, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x80, 0x02, 0x03, 0x02, 0x00,
        0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x80, 0x82, 0x03, 0x02, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x80, 0x02, 0x03, 0x02, 0x00, 0x0a,
        0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x82, 0x03, 0x02, 0x00, 0x0a, 0x00,
        0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x82, 0x03, 0x02, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00,
        0x00, 0x0b, 0x04, 0x80, 0x80, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00,
        0x0b, 0x04, 0x80, 0x80, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x82, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b,
        0x04, 0x80, 0x80, 0x08, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x04, 0x80, 0x80, 0x00, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x04,
        0x00, 0x80, 0x08, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x04, 0x00, 0x00, 0x01, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x04, 0x00,
        0x00, 0x00, 0x07, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x88, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x00, 0x81,
        0x08, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x08, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x13, 0x04, 0x80, 0x80, 0x00,
        0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x04, 0x80, 0x80, 0x08, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x02, 0x00, 0x00, 0x00, 0x0b,
        0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00,
        0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00,
        0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x0a,
        0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x23, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x23, 0x00, 0x00, 0x0a, 0x00,
        0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x23, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00,
        0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x03, 0x0a, 0x00, 0x80, 0x00, 0x03, 0x02, 0x00, 0x0a, 0xd8, 0x00, 0x00,
        0x0b, 0x0c, 0x80, 0x80, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0c, 0x80, 0x80, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b,
        0x0c, 0x80, 0x80, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0c, 0x80, 0x80, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0c,
        0x80, 0x80, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0c, 0x80, 0x00, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0c, 0x80,
        0x00, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0xd8, 0x00, 0x00, 0x0b, 0x0c, 0x80, 0x00, 0x80, 0x0b, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x00,
        0x00, 0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x00, 0x00, 0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x00, 0x00,
        0x83, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x40,
        0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0a, 0xe7, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x0a, 0x00,
        0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x10, 0x00, 0x00, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x10, 0x00, 0x00, 0x02, 0x01, 0x00,
        0x0a, 0x00, 0x00, 0x00, 0x02, 0x03, 0x10, 0x00, 0x00, 0x42, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x10, 0x10, 0x00, 0x02, 0x01, 0x00, 0x0a,
        0x00, 0x00, 0x00, 0x22, 0x01, 0x10, 0x10, 0x00, 0x06, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x04, 0x10, 0x10, 0x00, 0x10, 0x00, 0x00, 0x0a, 0x00,
        0x00, 0x00, 0x22, 0x01, 0x10, 0x10, 0x00, 0x02, 0x01, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01, 0x10, 0x10, 0x00, 0x00, 0x01, 0x00, 0x0a, 0x00, 0x00,
        0x00, 0x02, 0x04, 0x10, 0x10, 0x00, 0x10, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x10, 0x10, 0x00, 0x10, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00,
        0x22, 0x01, 0x10, 0x10, 0x00, 0x02, 0x01, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x03, 0x10, 0x10, 0x00, 0x42, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02,
        0x03, 0x10, 0x10, 0x00, 0x42, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x03, 0x10, 0x10, 0x00, 0x42, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x22, 0x01,
        0x10, 0x10, 0x00, 0x00, 0x04, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x04, 0x10, 0x10, 0x00, 0x0a, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x10,
        0x10, 0x00, 0x12, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x02, 0x01, 0x90, 0x01, 0x00, 0x22, 0x00, 0x00};
    static_assert(sizeof(CSurfaceType) == sizeof(aOriginalSurfaceInfo), "invalid size of aOriginalSurfaceInfo");
}  // namespace
