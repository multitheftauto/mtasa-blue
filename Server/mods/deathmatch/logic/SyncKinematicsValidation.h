/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  PURPOSE:     Server-side syncer kinematics validation
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/
#pragma once

class CElement;
class CPlayer;
class CVector;

bool ValidateSyncerKinematicsUpdate(CElement* pElement, CPlayer* pSyncer, const CVector& vecNewPosition);
