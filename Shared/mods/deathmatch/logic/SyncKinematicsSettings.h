/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  PURPOSE:     Server-side syncer kinematics hardening settings
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/
#pragma once

struct CSyncKinematicsSettings
{
    CSyncKinematicsSettings()
    {
        iMaxPositionDeltaPerPacket = 12;
        iLeashEnabled = 1;
    }

    // Max allowed position change per sync packet (metres). 0 = disable delta check.
    int iMaxPositionDeltaPerPacket;

    // 1 = reject sync when element ends up outside syncer leash distance. 0 = disable.
    int iLeashEnabled;
};

extern CSyncKinematicsSettings g_SyncKinematicsSettings;

static constexpr unsigned int MAX_VEHICLE_TRAILER_CHAIN = 4;
