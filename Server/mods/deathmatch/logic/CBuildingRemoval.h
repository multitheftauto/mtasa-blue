/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *               (Shared logic for modifications)
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/logic/CBuildingRemoval.h
 *  PURPOSE:     Header file for building removal.
 *
 *****************************************************************************/

#pragma once

class CBuildingRemoval
{
public:
    CBuildingRemoval(unsigned short usModel, float fRadius, const CVector& vecPos, signed char cInterior);
    ~CBuildingRemoval();

    float          GetRadius() { return m_fRadius; }
    const CVector& GetPosition() { return m_vecPos; }
    unsigned short GetModel() { return m_usModel; }
    signed char    GetInterior() { return m_cInterior; }

private:
    // m_cInterior -1 means all interiors. Plain char is unsigned on ARM, where -1 would turn into 255
    unsigned short m_usModel;
    CVector        m_vecPos;
    float          m_fRadius;
    signed char    m_cInterior;
};
