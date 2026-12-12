// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWindListener.cpp).
#include "BSHavok/bhkWindListener.h"
#ifdef TES4_FPS_UNLOCK
#include "BSHavok/bhkWorld.h"
#endif
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/linear/hkRotation.h>

// FUNCTION PC1.2.1 0x008984C0 XB1.2.1 ? PC1.2 0x006F0910 PC1.1 0x00721000 PC1.0 0x007212B0 XB1.0 ?.
bhkWindListener::bhkWindListener()
    : bhkEntityListener(1)
{
}

// GLOBAL PC1.2.1 0x00BA7B9C XB1.2.1 ? PC1.2 0x00B9C59C PC1.1 0x00B6251C PC1.0 0x00B488B4 XB1.0 ?. Name src: OR PDB
float bhkWindListener::fWindSpeed;
// GLOBAL PC1.2.1 0x00BA7BA0 XB1.2.1 ? PC1.2 0x00B9C5A0 PC1.1 0x00B62520 PC1.0 0x00B488B8 XB1.0 ?. Name src: OR PDB
float bhkWindListener::fWindDir;

// GLOBAL PC1.2.1 0x00B2E8A8 XB1.2.1 ? PC1.2 0x00B246C0 PC1.1 0x00AE61AC PC1.0 0x00AD0B9C XB1.0 ?. Name src: OR PDB
float bhkWindListener::fMaxWind = 250.0f;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008984A0 XB1.2.1 ? PC1.2 0x006F08F0 PC1.1 0x00720FE0 PC1.0 0x00721290 XB1.0 ?.
void bhkWindListener::SetWind(float afSpeed, float afAngle)
{
    fWindSpeed = bhkWindListener::fMaxWind * afSpeed;
    fWindDir = afAngle;
}

template <> NiPointer<bhkEntity> NiTSimpleList<NiPointer<bhkEntity> >::GetItem() const;

// Pushes every tracked body with the wind: a force along the wind direction, wobbled by the gust.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008984E0 XB1.2.1 0x827A1980 PC1.2 0x006F0940 PC1.1 0x00721020 PC1.0 0x007212D0 XB1.0 ?.
void bhkWindListener::Update(float afTime)
{
    if (!bEnabled || fWindSpeed == 0.0f)
        return;
    NiTSimpleList<NiPointer<bhkEntity> >* plist = &Entities;
#ifdef TES4_FPS_UNLOCK
    float fscale = bhkWorld::bFixedStepInterp ? 1.0f : (float)(1 - (int)(afTime / -0.0167f));
#else
    float fscale = (float)(1 - (int)(afTime / -0.0167f));
#endif
    for (; plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        bhkEntity* pEntity = plist->GetItem();
        hkRigidBody* pb = (hkRigidBody*)((bhkSerializable*)pEntity)->GethkObject();
        float fspeed = GetRandom(fWindSpeed) + fWindSpeed * 0.25f;
        fspeed = (fspeed < 0.0f) ? 0.0f : fspeed;
        if (fspeed > bhkWindListener::fMaxWind)
            fspeed = bhkWindListener::fMaxWind;
        fspeed *= fscale;
        float fdir = GetRandom(0.25f * NI_PI);
        fdir = fWindDir + fdir;
        if (fdir > NI_TWO_PI)
            fdir -= NI_TWO_PI;
        else if (fdir < 0.0f)
            fdir += NI_TWO_PI;
        hkVector4 wf;
        wf.set(0.0f, fspeed, 0.0f, 0.0f);
        hkVector4 kAxis;
        kAxis.set(0.0f, 0.0f, 1.0f, 0.0f);
        hkRotation windDir;
        windDir.setAxisAngle(kAxis, fdir);
        hkVector4 windF;
        windF.setRotatedDir(windDir, wf);
        if (pb)
            pb->applyForce(afTime, windF);
    }
}

// FUNCTION PC1.2.1 F0x004CD260 XB1.2.1 ? PC1.2 F0x004CD2B0 PC1.1 F0x004C1DF0 PC1.0 F0x004C1C10 XB1.0 ?.
bhkWindListener::~bhkWindListener()
{
}
