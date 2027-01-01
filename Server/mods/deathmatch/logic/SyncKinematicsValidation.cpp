/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  PURPOSE:     Server-side syncer kinematics validation
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "SyncKinematicsValidation.h"
#include "SyncKinematicsSettings.h"
#include "CTickRateSettings.h"
#include "CElement.h"
#include "CPlayer.h"
#include "Utils.h"

static float GetLeashDistanceForElement(const CElement* pElement)
{
    switch (pElement->GetType())
    {
        case CElement::VEHICLE:
            return static_cast<float>(g_TickRateSettings.iUnoccupiedVehicleSyncerDistance);
        case CElement::PED:
            return static_cast<float>(g_TickRateSettings.iPedSyncerDistance);
        case CElement::OBJECT:
            return 100.0f;
        default:
            return 100.0f;
    }
}

bool ValidateSyncerKinematicsUpdate(CElement* pElement, CPlayer* pSyncer, const CVector& vecNewPosition)
{
    if (!pElement || !pSyncer)
        return false;

    if (!vecNewPosition.IsValid())
        return false;

    const bool bDeltaCheck = g_SyncKinematicsSettings.iMaxPositionDeltaPerPacket > 0;
    const bool bLeashCheck = g_SyncKinematicsSettings.iLeashEnabled != 0;

    if (!bDeltaCheck && !bLeashCheck)
        return true;

    if (pElement->IsServerAuthorizedKinematicsSync())
    {
        pElement->SetServerAuthorizedKinematicsSync(false);
        return true;
    }

    if (bLeashCheck)
    {
        const float fMaxLeash = GetLeashDistanceForElement(pElement) + 15.0f;
        if (!IsPointNearPoint3D(pSyncer->GetPosition(), vecNewPosition, fMaxLeash))
            return false;
    }

    if (bDeltaCheck)
    {
        const float fMaxDelta = static_cast<float>(g_SyncKinematicsSettings.iMaxPositionDeltaPerPacket);
        if (DistanceBetweenPoints3D(pElement->GetPosition(), vecNewPosition) > fMaxDelta)
            return false;
    }

    return true;
}
