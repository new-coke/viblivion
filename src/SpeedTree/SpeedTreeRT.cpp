// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/SpeedTreeRT.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: SpeedTreeRT.cpp
//
//  *** INTERACTIVE DATA VISUALIZATION (IDV) PROPRIETARY INFORMATION ***
//
//      Copyright (c) 2001-2004 IDV, Inc.
//      All Rights Reserved.
//
//      IDV, Inc.
//      1233 Washington St. Suite 610
//      Columbia, SC 29201
//      Voice: (803) 799-1699
//      Fax:   (803) 931-0320
//      Web:   http://www.idvinc.com
//
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Interactive Data Visualization and may not 
//  be copied or disclosed except in accordance with the terms of that 
//  agreement.

#include <algorithm>
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkAngularDashpotAction.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkCylinderShape.h"
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkExtraData.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkMotorAction.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkSpringAction.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkTriangleShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "BSShared/BSArchive.h"
#include <fstream>
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <intrin.h>
#include "LibGlobals_Source/IdvGlobals.h"
#include <math.h>
#include "SpeedTree/Debug.h"
#include "SpeedTree/FileAccess.h"
#include "SpeedTree/FrondEngine.h"
#include "SpeedTree/IndexedGeometry.h"
#include "SpeedTree/Instances.h"
#include "SpeedTree/LeafGeometry.h"
#include "SpeedTree/LightingEngine.h"
#include "SpeedTree/ProjectedShadow.h"
#include "SpeedTree/SimpleBillboard.h"
#include "SpeedTree/SpeedTreeRT.h"
#include "SpeedTree/TreeEngine.h"
#include "SpeedTree/UpVector.h"
#include "SpeedTree/WindEngine.h"
#include "SpeedTree/StructsInfo.h"
#include <stdio.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include <time.h>
#ifdef VIBLIVION
#include <mutex>
#endif
#ifndef _WIN32
#include <stdexcept>
// MSVC's std::exception takes a message; libstdc++'s does not.
#define exception(x) std::runtime_error(x)
#endif
#define FULL_VERSION
//#include "SpeedTree/EvalCode.h"

using namespace std;

// static/global variables
// INIT PC1.2.1 0x00A10C40 XB1.2.1 ? PC1.2 0x00A0C9F0 PC1.1 0x009EECC0 PC1.0 0x009DD670 XB1.0 ?.
// DEST PC1.2.1 0x00A26E70 XB1.2.1 ? PC1.2 0x00A27610 PC1.1 0x009FB5B0 PC1.0 0x009E9F40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42984 XB1.2.1 ? PC1.2 0x00BA69E0 PC1.1 0x00B6D9EC PC1.0 0x00B53D5C XB1.0 ?. Name src: SpeedTreeRT 1.6.0
vector<CSpeedTreeRT*> SInstanceList::m_vUniqueTrees;
// GLOBAL PC1.2.1 0x00B4297C XB1.2.1 0x82A87070 PC1.2 0x00BA69D8 PC1.1 0x00B6D9E4 PC1.0 0x00B53D54 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
bool CSpeedTreeRT::m_bDropToBillboard = false;
// GLOBAL PC1.2.1 0x00B4297D XB1.2.1 0x82A87071 PC1.2 0x00BA69D9 PC1.1 0x00B6D9E5 PC1.0 0x00B53D55 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
bool CSpeedTreeRT::m_bTextureFlip = false;
unsigned int CSpeedTreeRT::m_uiAllRefCount = 0;
// GLOBAL PC1.2.1 0x00B2B5FC XB1.2.1 ? PC1.2 0x00B2F7D0 PC1.1 0x00AE82A0 PC1.0 0x00AD2C90 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
float CSpeedTreeRT::m_fHorizontalFadeStartAngle = 30.0f;
// GLOBAL PC1.2.1 0x00B2B600 XB1.2.1 ? PC1.2 0x00B2F7D4 PC1.1 0x00AE82A4 PC1.0 0x00AD2C94 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
float CSpeedTreeRT::m_fHorizontalFadeEndAngle = 60.0f;
// GLOBAL PC1.2.1 0x00B2B604 XB1.2.1 0x82A50188 PC1.2 0x00B2F7D8 PC1.1 0x00AE82A8 PC1.0 0x00AD2C98 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
float CSpeedTreeRT::m_fHorizontalFadeValue = 84.0f;

#ifdef VIBLIVION
namespace
{
    // Serializes CSpeedTreeRT shared instance/unique-tree vectors and refcounts across
    // main-thread cell unload/update and IOManager QueuedTreeModel::Run (G-215).
    // Heap-allocated so static teardown order at process exit can never hit a destroyed mutex.
    std::recursive_mutex& SpeedTreeInstanceLock( )
    {
        static std::recursive_mutex* const s_pLock = new std::recursive_mutex( );
        return *s_pLock;
    }
}
#endif

// INIT PC1.2.1 0x00A10C50 XB1.2.1 ? PC1.2 0x00A0CA00 PC1.1 0x009EECD0 PC1.0 0x009DD680 XB1.0 ?.
// DEST PC1.2.1 0x00A26EB0 XB1.2.1 ? PC1.2 0x00A27650 PC1.1 0x009FB550 PC1.0 0x009E9EE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2B614 XB1.2.1 ? PC1.2 0x00B2F7E8 PC1.1 0x00AE82B8 PC1.0 0x00AD2CA8 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
static string g_strError;
// INIT PC1.2.1 0x00A10C60 XB1.2.1 ? PC1.2 0x00A0CA10 PC1.1 0x009EECE0 PC1.0 0x009DD690 XB1.0 ?.
// DEST PC1.2.1 0x00A26EE0 XB1.2.1 ? PC1.2 0x00A27680 PC1.1 0x009FB580 PC1.0 0x009E9F10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2B630 XB1.2.1 ? PC1.2 0x00B2F804 PC1.1 0x00AE82D4 PC1.0 0x00AD2CC4 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
static string g_strKey;

// enumerations
// Type location src: OR PDB.
enum ESpeedTreeInternalEvent
{
    STIE_CLIENT_CHANGED_WIND,
    STIE_CLIENT_CHANGED_CAMERA,
    STIE_UNKNOWN
};

// Type location src: OR PDB.
enum ESpeedTreeSizes
{
    STS_MIN_BOX     = 0,    // (x, y, z) min of orthographic bounding box
    STS_MAX_BOX     = 3,    // (x, y, z) max of orthographic bounding box
    STS_BB_SIZE     = 6,    // width of simple billboard (last LOD)
    STS_COUNT       = 7
};

///////////////////////////////////////////////////////////////////////
//  SEmbeddedTexCoords definition
//
//  Used to store leaf map texture coordinates from a composite leaf map
//  as well as billboard texture coordinates.

// Type location src: FNV PDB.
// CLASS SEmbeddedTexCoords. Name src: SpeedTreeRT 1.6.0
struct SEmbeddedTexCoords
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SEmbeddedTexCoords( ) :
            m_nNumLeafMaps(0),
            m_pLeafTexCoords(NULL),
            m_nNumBillboards(0),
            m_pBillboardTexCoords(NULL),
            m_nNumFrondMaps(0),
            m_pFrondTexCoords(NULL)
        {
            m_afShadowTexCoords[0] = 1.0f;
            m_afShadowTexCoords[1] = 1.0f;

            m_afShadowTexCoords[2] = 0.0f;
            m_afShadowTexCoords[3] = 1.0f;

            m_afShadowTexCoords[4] = 0.0f;
            m_afShadowTexCoords[5] = 0.0f;

            m_afShadowTexCoords[6] = 1.0f;
            m_afShadowTexCoords[7] = 0.0f;
        }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x00788B90 XB1.2.1 0x8269C3E0 PC1.2 0x00929F10 PC1.1 0x00939290 PC1.0 0x00939120 XB1.0 ?.
        ~SEmbeddedTexCoords( )
        {
            delete[] m_pLeafTexCoords;
            m_pLeafTexCoords = NULL;

            delete[] m_pBillboardTexCoords;
            m_pBillboardTexCoords = NULL;

            delete[] m_pFrondTexCoords;
            m_pFrondTexCoords = NULL;
        }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const SEmbeddedTexCoords& operator=(const SEmbeddedTexCoords& sRight)
        {
            if (&sRight != this)
            {
                // copy leaf texture coordinates
                if (sRight.m_pLeafTexCoords)
                {
                    m_nNumLeafMaps = sRight.m_nNumLeafMaps;
                    m_pLeafTexCoords = new float[m_nNumLeafMaps * 8];
                    memcpy(m_pLeafTexCoords, sRight.m_pLeafTexCoords, m_nNumLeafMaps * 8 * sizeof(float));
                }
                // copy billboard texture coordinates
                if (sRight.m_pBillboardTexCoords)
                {
                    m_nNumBillboards = sRight.m_nNumBillboards;
                    m_pBillboardTexCoords = new float[m_nNumBillboards * 8];
                    memcpy(m_pBillboardTexCoords, sRight.m_pBillboardTexCoords, m_nNumBillboards * 8 * sizeof(float));
                }
                // copy frond texture coordinates
                if (sRight.m_pFrondTexCoords)
                {
                    m_nNumFrondMaps = sRight.m_nNumFrondMaps;
                    m_pFrondTexCoords = new float[m_nNumFrondMaps * 8];
                    memcpy(m_pFrondTexCoords, sRight.m_pFrondTexCoords, m_nNumFrondMaps * 8 * sizeof(float));
                }

                m_strCompositeFilename = sRight.m_strCompositeFilename;
                memcpy(m_afShadowTexCoords, sRight.m_afShadowTexCoords, 8 * sizeof(float));
            }

            return *this;
        }

        int         m_nNumLeafMaps;             // number of leaf texture coordinate sets. Name src: SpeedTreeRT 1.6.0
        float*      m_pLeafTexCoords;           // array of leaf texture coordinates. Name src: SpeedTreeRT 1.6.0
        int         m_nNumBillboards;           // number of billboard texture coordinate sets. Name src: SpeedTreeRT 1.6.0
        float*      m_pBillboardTexCoords;      // array of billboard texture coordinates. Name src: SpeedTreeRT 1.6.0

        int         m_nNumFrondMaps;            // number of separate frond texture maps. Name src: SpeedTreeRT 1.6.0
        float*      m_pFrondTexCoords;          // array of frond texture coordinates. Name src: SpeedTreeRT 1.6.0

        string      m_strCompositeFilename;     // filename of composite map holding leaf, frond, and billboard textures. Name src: SpeedTreeRT 1.6.0
        float       m_afShadowTexCoords[8];     // self-shadow tex coords (may or may not index a composite map). Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////
//  SShape definition
//
//  Defines the shapes used for collision objects.

// Type location src: FNV PDB.
// CLASS SShape. Name src: SpeedTreeRT 1.6.0
struct SShape
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SShape( ) :
            m_eType(CSpeedTreeRT::CO_SPHERE)
        {
            m_afPosition[0] = m_afPosition[1] = m_afPosition[2] = 0.0f;
            m_afDimensions[0] = m_afDimensions[1] = m_afDimensions[2] = 0.0f;
        }

        CSpeedTreeRT::ECollisionObjectType  m_eType;            // CO_SPHERE, CO_CYLINDER, or CO_BOX. Name src: SpeedTreeRT 1.6.0
        float                               m_afPosition[3];    // center of shape. Name src: SpeedTreeRT 1.6.0
        float                               m_afDimensions[3];  // dimensions of shape (each type interprets differently). Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////
//  SCollisionObjects definition
//
//  A wrapper used to hide the STL vector type from the application.

// Type location src: FNV PDB.
// CLASS SCollisionObjects. Name src: SpeedTreeRT 1.6.0
struct SCollisionObjects
{
// Name src: SpeedTreeRT 1.6.0. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00788BE0 XB1.2.1 0x8269C1C0 PC1.2 0x00929F60 PC1.1 0x009392F0 PC1.0 0x00939180 XB1.0 ?.
        void            TransformAll(CTransform& cTransform)
        {
            for (vector<SShape>::iterator i = m_vObjects.begin( ); i != m_vObjects.end( ); ++i)
            {
                // transform base point
                CVec3 cPos(i->m_afPosition[0], i->m_afPosition[1], i->m_afPosition[2]);
                cPos = cPos * cTransform;
                i->m_afPosition[0] = cPos[0];
                i->m_afPosition[1] = cPos[1];
                i->m_afPosition[2] = cPos[2];

                // transform the dimensions
                if (i->m_eType == CSpeedTreeRT::CO_SPHERE)
                {
                    // the sphere is always meant to be perfectly round,
                    // so we've chosen to scale the radius arbitrarily by
                    // the x-axis scale factor
                    i->m_afDimensions[0] *= cTransform.m_afData[0][0];
                }
                else if (i->m_eType == CSpeedTreeRT::CO_CYLINDER)
                {
                    // the cylinder collision object was not meant to
                    // lie on anything but the up axis, so an arbitrary
                    // transform can wreak some havoc.
                    i->m_afDimensions[0] *= cTransform.m_afData[0][0];
                    i->m_afDimensions[1] *= cTransform.m_afData[0][0];
                }
                else if (i->m_eType == CSpeedTreeRT::CO_BOX)
                {
                    i->m_afDimensions[0] *= cTransform.m_afData[0][0];
                    i->m_afDimensions[1] *= cTransform.m_afData[1][1];
                    i->m_afDimensions[2] *= cTransform.m_afData[2][2];
                }
            }
        }

        vector<SShape>  m_vObjects;         // collection of all collision objects in tree. Name src: SpeedTreeRT 1.6.0
};                                      

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry constructor definition

// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007879A0 XB1.2.1 ? PC1.2 0x00928D20 PC1.1 0x00938380 PC1.0 0x00938210 XB1.0 ?.
CSpeedTreeRT::SGeometry::SGeometry( ) :
    m_fBranchAlphaTestValue(-1.0f),
    m_fFrondAlphaTestValue(-1.0f)
{
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry destructor definition

// FUNCTION PC1.2.1 0x00787B20 XB1.2.1 0x8269AF48 PC1.2 0x00928EA0 PC1.1 0x00938510 PC1.0 0x009383A0 XB1.0 ?.
CSpeedTreeRT::SGeometry::~SGeometry( )
{
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry::SIndexed constructor definition

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::SGeometry::SIndexed::SIndexed( ) :
    m_usVertexCount(0),
    m_nDiscreteLodLevel(-1),
    m_pColors(NULL),
    m_pNormals(NULL),
    m_pBinormals(NULL),
    m_pTangents(NULL),
    m_pCoords(NULL),
    m_pTexCoords0(NULL),
    m_pTexCoords1(NULL),
    m_pWindWeights(NULL),
    m_pWindMatrixIndices(NULL),
    m_usNumStrips(0),
    m_pStripLengths(NULL),
    m_pStrips(NULL)
{
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry::SIndexed destructor definition

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::SGeometry::SIndexed::~SIndexed( )
{
    // these tables are deleted in ~CIndexedGeometry( )
    m_pColors = NULL;
    m_pNormals = NULL;
    m_pBinormals = NULL;
    m_pTangents = NULL;
    m_pCoords = NULL;
    m_pTexCoords0 = NULL;
    m_pTexCoords1 = NULL;
    m_pWindWeights = NULL;
    m_pWindMatrixIndices = NULL;
    m_pStripLengths = NULL;
    m_pStrips = NULL;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry::SLeaf constructor definition

// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00786F30 XB1.2.1 ? PC1.2 0x00928290 PC1.1 0x00937A60 PC1.0 0x009378F0 XB1.0 ?.
CSpeedTreeRT::SGeometry::SLeaf::SLeaf( ) :
    m_bIsActive(false),
    m_fAlphaTestValue(-1.0f),
    m_nDiscreteLodLevel(-1),
    m_usLeafCount(0),
    m_pLeafMapIndices(NULL),
    m_pLeafClusterIndices(NULL),
    m_pCenterCoords(NULL),
    m_pColors(NULL),
    m_pNormals(NULL),
    m_pBinormals(NULL),
    m_pTangents(NULL),
    m_pLeafMapTexCoords(NULL),
    m_pLeafMapCoords(NULL),
    m_pWindWeights(NULL),
    m_pWindMatrixIndices(NULL)
{
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry::SLeaf destructor definition
// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00786F70 XB1.2.1 ? PC1.2 0x009282D0 PC1.1 0x00937AA0 PC1.0 0x00937930 XB1.0 ?.
CSpeedTreeRT::SGeometry::SLeaf::~SLeaf( )
{
    // this data is deleted in CLeafGeometry::SLodGeometry::~SLodGeometry( )
    m_pLeafMapIndices = NULL;
    m_pLeafClusterIndices = NULL;
    m_pCenterCoords = NULL;
    m_pColors = NULL;
    m_pNormals = NULL;
    m_pBinormals = NULL;
    m_pTangents = NULL;
    m_pLeafMapTexCoords = NULL;
    m_pLeafMapCoords = NULL;
    m_pWindWeights = NULL;
    m_pWindMatrixIndices = NULL;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry::SBillboard constructor definition

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::SGeometry::SBillboard::SBillboard( ) :
    m_bIsActive(false),
    m_pTexCoords(NULL),
    m_pCoords(NULL),
    m_fAlphaTestValue(-1.0f),
    m_sBillboardIndex(0)
{
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SGeometry::SBillboard destructor definition

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::SGeometry::SBillboard::~SBillboard( )
{
    m_pTexCoords = NULL; // deleted in SEmbeddedTexCoords
    m_pCoords = NULL; // deleted in CSimpleBillboard
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::STextures constructor definition
// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00786FA0 XB1.2.1 ? PC1.2 0x00928300 PC1.1 0x00937AD0 PC1.0 0x00937960 XB1.0 ?.
CSpeedTreeRT::STextures::STextures( ) :
    m_pBranchTextureFilename(NULL),
    m_uiLeafTextureCount(0),
    m_pLeafTextureFilenames(NULL),
    m_uiFrondTextureCount(0),
    m_pFrondTextureFilenames(NULL),
    m_pCompositeFilename(NULL),
    m_pSelfShadowFilename(NULL)
{
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::STextures destructor definition
// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00786FC0 XB1.2.1 0x8269A568 PC1.2 0x00928320 PC1.1 0x00937AF0 PC1.0 0x00937980 XB1.0 ?.
CSpeedTreeRT::STextures::~STextures( )
{
    delete[] m_pLeafTextureFilenames;
    m_pLeafTextureFilenames = NULL;

    delete[] m_pFrondTextureFilenames;
    m_pFrondTextureFilenames = NULL;

    m_pBranchTextureFilename = NULL;
    m_pCompositeFilename = NULL;
    m_pSelfShadowFilename = NULL;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::CSpeedTreeRT definition
//
//  This is the default constructor exposed to the application.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::CSpeedTreeRT( ) :
    m_pBranchGeometry(NULL),
    m_pEngine(NULL),
    m_pLightingEngine(NULL),
    m_pWindEngine(NULL),
    m_pSimpleBillboard(NULL),
    m_pLeafGeometry(NULL),
    m_eLeafLodMethod(LOD_SMOOTH),
    m_fLeafLodTransitionRadius(0.07f),
    m_fLeafLodCurveExponent(0.7f),
    m_fLeafTransitionFactor(0.0f),
    m_pLeafLodSizeFactors(NULL),
    m_pInstanceRefCount(NULL),
    m_pInstanceData(NULL),
    m_pTreeSizes(NULL),
    m_ucTargetAlphaValue(0x54),
    m_bTreeComputed(false),
    m_fLeafSizeIncreaseFactor(0.5f),
    m_pEmbeddedTexCoords(NULL),
    m_pCollisionObjects(NULL),
    m_pFrondEngine(NULL),
    m_nBranchWindLevel(-1),
    m_nFrondLevel(-1),
    m_usNumFrondLodLevels(0),
    m_pProjectedShadow(NULL),
    m_usNum360Billboards(0),
    m_pUserData(NULL),
    m_bHorizontalBillboard(false),
    m_b360Billboard(false)
{
    try
    {
        m_pWindEngine = new CWindEngine;
        m_pBranchGeometry = new CIndexedGeometry(m_pWindEngine);
        m_pEngine = new CTreeEngine(m_pBranchGeometry);
        m_pLightingEngine = new CLightingEngine;
        m_pLeafGeometry = new CLeafGeometry(m_pWindEngine);
        m_pSimpleBillboard = new CSimpleBillboard;
        m_pTreeSizes = new float[STS_COUNT];
        m_pInstanceRefCount = new unsigned int;
        *m_pInstanceRefCount = 1;
        m_pInstanceList = new SInstanceList;

        // fronds
        m_pFrondEngine = new CFrondEngine;
        m_pFrondGeometry = new CIndexedGeometry(m_pWindEngine, true);

        // add to global tree list
#ifdef VIBLIVION
        {
            std::lock_guard<std::recursive_mutex> kLock(SpeedTreeInstanceLock( ));
            SInstanceList::m_vUniqueTrees.push_back(this);
            m_uiAllRefCount++;
        }
#else
        SInstanceList::m_vUniqueTrees.push_back(this);
        m_uiAllRefCount++;
#endif

        CIdvBranch::SetLightingEngine(m_pLightingEngine);

        // setup initial tree extents
        m_pTreeSizes[STS_MIN_BOX + 0] = 0.0f;
        m_pTreeSizes[STS_MIN_BOX + 1] = 0.0f;
        m_pTreeSizes[STS_MIN_BOX + 2] = 0.0f;
        m_pTreeSizes[STS_MAX_BOX + 0] = 1.0f;
        m_pTreeSizes[STS_MAX_BOX + 1] = 1.0f;
        m_pTreeSizes[STS_MAX_BOX + 2] = 1.0f;
        m_pTreeSizes[STS_BB_SIZE] = 1.0f;

        // zero out horizontal coords
        for (int i = 0; i < 12; ++i)
            m_afHorizontalCoords[i] = 0.0f;
    }

    SpeedTreeCatch("CSpeedTreeRT::CSpeedTreeRT( )")
    SpeedTreeCatchAll("CSpeedTreeRT::CSpeedTreeRT( )");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::CSpeedTreeRT definition
//
//  This is the constructor used for instancing that is hidden from
//  the application.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0078D9E0 XB1.2.1 0x826A34D8 PC1.2 0x0092F190 PC1.1 0x0093DE10 PC1.0 0x0093DCB0 XB1.0 ?.
CSpeedTreeRT::CSpeedTreeRT(const CSpeedTreeRT* pOrig) :
    // general
    m_pEngine(pOrig->m_pEngine),
    m_pBranchGeometry(pOrig->m_pBranchGeometry),
    m_pLeafGeometry(pOrig->m_pLeafGeometry),
    m_pLightingEngine(pOrig->m_pLightingEngine),
    m_pWindEngine(pOrig->m_pWindEngine),
    m_pSimpleBillboard(pOrig->m_pSimpleBillboard),
    m_pFrondEngine(pOrig->m_pFrondEngine),
    m_pFrondGeometry(pOrig->m_pFrondGeometry),
    m_nBranchWindLevel(pOrig->m_nBranchWindLevel),
    m_nFrondLevel(pOrig->m_nFrondLevel),
    m_usNumFrondLodLevels(pOrig->m_usNumFrondLodLevels),
    // leaf lod
    m_eLeafLodMethod(pOrig->m_eLeafLodMethod),
    m_fLeafLodTransitionRadius(pOrig->m_fLeafLodTransitionRadius),
    m_fLeafLodCurveExponent(pOrig->m_fLeafLodCurveExponent),
    m_fLeafSizeIncreaseFactor(pOrig->m_fLeafSizeIncreaseFactor),
    m_fLeafTransitionFactor(pOrig->m_fLeafTransitionFactor),
    m_pLeafLodSizeFactors(pOrig->m_pLeafLodSizeFactors),
    // instancing
    m_pInstanceRefCount(pOrig->m_pInstanceRefCount),
    m_pInstanceList(pOrig->m_pInstanceList),
    // other
    m_pTreeSizes(pOrig->m_pTreeSizes),
    m_ucTargetAlphaValue(pOrig->m_ucTargetAlphaValue),
    m_bTreeComputed(pOrig->m_bTreeComputed),
    // texcoords
    m_pEmbeddedTexCoords(pOrig->m_pEmbeddedTexCoords),
    m_b360Billboard(pOrig->m_b360Billboard),
    m_bHorizontalBillboard(pOrig->m_bHorizontalBillboard),
    // collision objects
    m_pCollisionObjects(pOrig->m_pCollisionObjects),
    // shadow projection
    m_pProjectedShadow(pOrig->m_pProjectedShadow),
    m_usNum360Billboards(pOrig->m_usNum360Billboards),
    // user data
    m_pUserData(pOrig->m_pUserData)
{
    try
    {
        st_assert(pOrig);
        st_assert(pOrig->m_pEngine);
        st_assert(m_pInstanceRefCount);

        // add to parent's instance list
#ifdef VIBLIVION
        std::lock_guard<std::recursive_mutex> kLock(SpeedTreeInstanceLock( ));
#endif
        m_pInstanceList->m_vInstances.push_back(this);

        // copy horizontal billboard coordinates
        memcpy(m_afHorizontalCoords, pOrig->m_afHorizontalCoords, 12 * sizeof(float));

        // reference counting for instances
        (*m_pInstanceRefCount)++;
        m_pInstanceData = new STreeInstanceData;
        m_pInstanceData->m_pParent = pOrig;
        m_pInstanceData->m_cPosition = pOrig->m_pEngine->GetPosition( );
        m_pInstanceData->m_fLodLevel = pOrig->GetLodLevel( );

        m_uiAllRefCount++;
    }

    SpeedTreeCatch("CSpeedTreeRT::CSpeedTreeRT(CSpeedTreeRT*)")
    SpeedTreeCatchAll("CSpeedTreeRT::CSpeedTreeRT(CSpeedTreeRT*)");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::~CSpeedTreeRT definition

// Args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078C9B0 XB1.2.1 0x826A1F00 PC1.2 0x0092E160 PC1.1 0x0093CF10 PC1.0 0x0093CDB0 XB1.0 ?.
CSpeedTreeRT::~CSpeedTreeRT( )
{
#ifdef VIBLIVION
    std::lock_guard<std::recursive_mutex> kLock(SpeedTreeInstanceLock( ));
#endif
    // delete tree from global tree list (if not an instance)
    if (!m_pInstanceData)
    {
        vector<CSpeedTreeRT*>::iterator iFind = find(SInstanceList::m_vUniqueTrees.begin( ), SInstanceList::m_vUniqueTrees.end( ), this);

        // there shouldn't be any reason why this won't be found, but we're being careful
        if (iFind != SInstanceList::m_vUniqueTrees.end( ))
            (void) SInstanceList::m_vUniqueTrees.erase(iFind);
    }
    
    // instance reference counting
    st_assert(m_pInstanceRefCount);
    (*m_pInstanceRefCount)--;

    // if this tree was an instance
    if (m_pInstanceData)
    {
        // find the instance in the parent's instance list and delete it
        st_assert(m_pInstanceList);
        vector<CSpeedTreeRT*>::iterator iFind = find(m_pInstanceList->m_vInstances.begin( ), m_pInstanceList->m_vInstances.end( ), this);
        st_assert(iFind != m_pInstanceList->m_vInstances.end( ));
#ifdef VIBLIVION
        if (iFind != m_pInstanceList->m_vInstances.end( ))
            (void) m_pInstanceList->m_vInstances.erase(iFind);
#else
        (void) m_pInstanceList->m_vInstances.erase(iFind);
#endif

        // delete the data
        delete m_pInstanceData;
        m_pInstanceData = NULL;
    }

    // if this is the last class to hold these pointers, they should be deleted
    if (*m_pInstanceRefCount == 0)
    {
        DeleteTransientData( );
        delete m_pBranchGeometry;
        delete m_pLightingEngine;
        delete m_pWindEngine;
        delete m_pLeafGeometry;
        delete m_pSimpleBillboard;
        delete m_pEngine;
        delete m_pInstanceRefCount;
        delete m_pInstanceList;
        delete[] m_pTreeSizes;
        delete m_pCollisionObjects;
        delete m_pEmbeddedTexCoords;
        delete m_pFrondEngine;
        delete m_pFrondGeometry;
        delete m_pLeafLodSizeFactors;
        delete m_pProjectedShadow;
        delete[] m_pUserData;
    }

    // null the pointers because delete has been called on this
    // instance even though memory may not necessarily be freed.

    //lint -save -e672
    m_pBranchGeometry = NULL;
    m_pLightingEngine = NULL;
    m_pWindEngine = NULL;
    m_pLeafGeometry = NULL;
    m_pSimpleBillboard = NULL;
    m_pEngine = NULL;
    m_pInstanceRefCount = NULL;
    m_pTreeSizes = NULL;
    m_pInstanceList = NULL;
    m_pCollisionObjects = NULL;
    m_pEmbeddedTexCoords = NULL;
    m_pFrondEngine = NULL;
    m_pFrondGeometry = NULL;
    m_pLeafLodSizeFactors = NULL;
    m_pProjectedShadow = NULL;
    m_pUserData = NULL;
    //lint -restore 

    if (!--m_uiAllRefCount)
        CIdvBezierSpline::ClearCache( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::operator new definition
//
//  These operators ensure that the memory allocation is handled using the
//  C run-time (CRT) library linked by the DLL.  This enables the DLL to be
//  used by applications using a different CRT.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void* CSpeedTreeRT::operator new(size_t nSize)
{
    return ::operator new(nSize);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::operator delete definition
//
//  These operators ensure that the memory allocation is handled using the
//  C run-time (CRT) library linked by the DLL.  This enables the DLL to be
//  used by applications using a different CRT.

// Name src: SpeedTreeRT. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00401F20 XB1.2.1 ? PC1.2 F0x00401F30 PC1.1 F0x00401FC0 PC1.0 F0x00401EC0 XB1.0 ?.
void CSpeedTreeRT::operator delete(void* pRawMemory)
{
    ::operator delete(pRawMemory);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::operator new[] definition
//
//  These operators ensure that the memory allocation is handled using the
//  C run-time (CRT) library linked by the DLL.  This enables the DLL to be
//  used by applications using a different CRT.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void* CSpeedTreeRT::operator new[](size_t nSize)
{
    return ::new char[nSize];
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::operator delete[] definition
//
//  These operators ensure that the memory allocation is handled using the
//  C run-time (CRT) library linked by the DLL.  This enables the DLL to be
//  used by applications using a different CRT.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::operator delete[](void* pRawMemory)
{
    ::delete[] pRawMemory;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::Compute definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078CCA0 XB1.2.1 0x826A2290 PC1.2 0x0092E450 PC1.1 0x0093D140 PC1.0 0x0093CFE0 XB1.0 ?.
bool CSpeedTreeRT::Compute(const float* pTransform, unsigned int nSeed, bool bCompositeStrips)
{
    try
    {
        if (!m_bTreeComputed)
        {
            // compute tree's geometry
            CIdvBranch::SetFrondEngine(m_pFrondEngine);
            m_pEngine->SetSeed(nSeed);
            m_pEngine->Compute(m_fLeafSizeIncreaseFactor);
            m_pFrondEngine->Compute(m_pFrondGeometry, m_pLightingEngine);
            m_usNumFrondLodLevels = m_pFrondGeometry->GetNumLodLevels( );

            m_pEngine->InitTables( );

            // compute static lighting
            if (m_pLightingEngine->GetLeafLightingMethod( ) == CSpeedTreeRT::LIGHT_STATIC)
                ComputeLeafStaticLighting( );

            // prep wind and leaves
            const SIdvWindInfo& sWindInfo = m_pEngine->GetWindData( );
            m_pWindEngine->Init(sWindInfo);
            m_pLeafGeometry->Init(static_cast<unsigned short>(m_pEngine->GetNumLeafLodLevels( )), m_pEngine->GetAllLeaves( ), m_pEngine->GetLeafInfo( ));

            // move embedeed texcoords (from file) into leaf geometry class and fronds
            if (m_pEmbeddedTexCoords)
            {
                for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumLeafMaps; ++i)
                    m_pLeafGeometry->SetTextureCoords(i, &(m_pEmbeddedTexCoords->m_pLeafTexCoords[i * 8]));
                
                for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumFrondMaps; ++i)
                    m_pFrondEngine->SetTextureCoords(m_pFrondGeometry, i, &(m_pEmbeddedTexCoords->m_pFrondTexCoords[i * 8]), m_bTextureFlip);
            }

            // for each branch LOD level, convert all strips to single strip using
            // degenerate triangles
            if (bCompositeStrips)
            {
                m_pBranchGeometry->CombineStrips( );
                m_pFrondGeometry->CombineStrips(false);
            }

            // apply optional transformation
            if (pTransform)
            {
                CTransform cTransform;
                memcpy((void*) cTransform.m_afData, pTransform, 16 * sizeof(float));

                m_pBranchGeometry->Transform(cTransform);
                m_pLeafGeometry->Transform(cTransform);
                m_pFrondGeometry->Transform(cTransform);
                if (m_pCollisionObjects)
                    m_pCollisionObjects->TransformAll(cTransform);
            }

            // retrieve extents from branch and leaf geometry classes
            CRegion cExtents;
            m_pBranchGeometry->ComputeExtents(cExtents);
            m_pLeafGeometry->ComputeExtents(cExtents);
            m_pFrondGeometry->ComputeExtents(cExtents);

            memcpy(m_pTreeSizes + STS_MIN_BOX, cExtents.m_cMin.m_afData, 3 * sizeof(float)); 
            memcpy(m_pTreeSizes + STS_MAX_BOX, cExtents.m_cMax.m_afData, 3 * sizeof(float)); 

            // figure out how wide the billboard should be
            CVec3 cOrigin(0.0f, 0.0f, 0.0f);
            //lint -save -e666
#ifdef UPVECTOR_POS_Y
            float fDimension = cOrigin.Distance(CVec3(m_pTreeSizes[0], m_pTreeSizes[2], 0.0f));
            fDimension = __max(fDimension, cOrigin.Distance(CVec3(m_pTreeSizes[0], m_pTreeSizes[5], 0.0f)));
            fDimension = __max(fDimension, cOrigin.Distance(CVec3(m_pTreeSizes[3], m_pTreeSizes[2], 0.0f)));
            fDimension = __max(fDimension, cOrigin.Distance(CVec3(m_pTreeSizes[3], m_pTreeSizes[5], 0.0f)));
#else
            float fDimension = cOrigin.Distance(CVec3(m_pTreeSizes[0], m_pTreeSizes[1], 0.0f));
            fDimension = __max(fDimension, cOrigin.Distance(CVec3(m_pTreeSizes[0], m_pTreeSizes[4], 0.0f)));
            fDimension = __max(fDimension, cOrigin.Distance(CVec3(m_pTreeSizes[3], m_pTreeSizes[1], 0.0f)));
            fDimension = __max(fDimension, cOrigin.Distance(CVec3(m_pTreeSizes[3], m_pTreeSizes[4], 0.0f)));
#endif
            //lint -restore
            m_pTreeSizes[STS_BB_SIZE] = fDimension * 2.0f;

            // compute the self-shadow coordinates
            if (m_pProjectedShadow)
                ComputeSelfShadowTexCoords( );

            // setup the horizontal billboard
            SetupHorizontalBillboard( );

            // some operations are not valid once the geometry has been computed
            m_bTreeComputed = true;
        }
        else
            SetError("Compute() called more than once for single tree model (ignored)");
    }

    SpeedTreeCatch("CSpeedTreeRT::Compute")
    SpeedTreeCatchAll("CSpeedTreeRT::Compute");

    return m_bTreeComputed;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::Clone definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT* CSpeedTreeRT::Clone(float x, float y, float z, unsigned int nSeed) const
{
    CSpeedTreeRT* pClone = NULL;
    try
    {
        if (m_pEngine->TransientDataIntact( ))
        {
            // allocate the clone
            pClone = new CSpeedTreeRT;

            // copy all of the appropriate data
            *pClone->m_pLightingEngine = *m_pLightingEngine;
            *pClone->m_pWindEngine = *m_pWindEngine;
            *pClone->m_pFrondEngine = *m_pFrondEngine;

            pClone->m_pBranchGeometry->EnableVertexWeighting(m_pBranchGeometry->IsVertexWeightingEnabled( ));
            pClone->m_pBranchGeometry->EnableManualLighting(m_pLightingEngine->GetBranchLightingMethod( ) == LIGHT_STATIC);
            pClone->m_pBranchGeometry->SetWindMethod(m_pWindEngine->GetBranchWindMethod( ));

            pClone->m_pFrondGeometry->EnableVertexWeighting(m_pFrondGeometry->IsVertexWeightingEnabled( ));
            pClone->m_pFrondGeometry->EnableManualLighting(m_pLightingEngine->GetFrondLightingMethod( ) == LIGHT_STATIC);
            pClone->m_pFrondGeometry->SetWindMethod(m_pWindEngine->GetFrondWindMethod( ));

            pClone->m_pLeafGeometry->EnableVertexWeighting(m_pLeafGeometry->IsVertexWeightingEnabled( ));
            pClone->m_pLeafGeometry->EnableManualLighting(m_pLightingEngine->GetLeafLightingMethod( ) == LIGHT_STATIC);

            pClone->m_ucTargetAlphaValue = m_ucTargetAlphaValue;

            m_pEngine->Clone(pClone->m_pEngine, CVec3(x, y, z), nSeed);

            // copy embedded coordinate if they exist
            if (m_pEmbeddedTexCoords)
            {
                pClone->m_pEmbeddedTexCoords = new SEmbeddedTexCoords;
                *pClone->m_pEmbeddedTexCoords = *m_pEmbeddedTexCoords;
            }
            // copy projected shadow if it exists
            if (m_pProjectedShadow)
            {
                pClone->m_pProjectedShadow = new CProjectedShadow;
                *pClone->m_pProjectedShadow = *m_pProjectedShadow;
            }
            // copy collision objects if they exist
            if (m_pCollisionObjects)
            {
                pClone->m_pCollisionObjects = new SCollisionObjects;
                *pClone->m_pCollisionObjects = *m_pCollisionObjects;
            }
            // copy m_pLeafLodSizeFactors if allocated
            if (m_pLeafLodSizeFactors)
            {
                pClone->m_pLeafLodSizeFactors = new float[GetNumLeafLodLevels( )];
                memcpy(pClone->m_pLeafLodSizeFactors, m_pLeafLodSizeFactors, GetNumLeafLodLevels( ) * sizeof(float));
            }
            // copy user data if it exists
            if (m_pUserData)
                pClone->m_pUserData = CopyUserData(m_pUserData);

            pClone->m_eLeafLodMethod = m_eLeafLodMethod;
            pClone->m_fLeafLodTransitionRadius = m_fLeafLodTransitionRadius;
            pClone->m_fLeafLodCurveExponent = m_fLeafLodCurveExponent;
            pClone->m_fLeafSizeIncreaseFactor = m_fLeafSizeIncreaseFactor;
            pClone->m_fLeafTransitionFactor = m_fLeafTransitionFactor;
            pClone->m_usNumFrondLodLevels = m_usNumFrondLodLevels;
            pClone->m_b360Billboard = m_b360Billboard;
            pClone->m_bHorizontalBillboard = m_bHorizontalBillboard;

            // copy horizontal billboard coordinates
            memcpy(pClone->m_afHorizontalCoords, m_afHorizontalCoords, 12 * sizeof(float));

            st_assert(pClone);
            st_assert(pClone->m_pEngine);
        }
        else
            SetError("cannot Clone() after calling DeleteTransientData()");
    }

    SpeedTreeCatch("CSpeedTreeRT::Clone")
    SpeedTreeCatchAll("CSpeedTreeRT::Clone");

    return pClone;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::InstanceOf definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787050 XB1.2.1 0x8269A5C0 PC1.2 0x009283B0 PC1.1 0x00937B70 PC1.0 0x00937A00 XB1.0 ?.
const CSpeedTreeRT* CSpeedTreeRT::InstanceOf(void) const
{
    const CSpeedTreeRT* pParent = NULL;
    if (m_pInstanceData)
        pParent = m_pInstanceData->m_pParent;

    return pParent;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::MakeInstance definition

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0078DC10 XB1.2.1 0x826A3830 PC1.2 0x0092F3C0 PC1.1 0x0093E070 PC1.0 0x0093DF10 XB1.0 ?.
CSpeedTreeRT* CSpeedTreeRT::MakeInstance(void)
{
    CSpeedTreeRT* pInstance = NULL;
    try
    {
        // Oblivion's build has no TransientDataIntact() check here.
        pInstance = new CSpeedTreeRT(this);
    }

    SpeedTreeCatch("CSpeedTreeRT::MakeInstance")
    SpeedTreeCatchAll("CSpeedTreeRT::MakeInstance");

    return pInstance;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::DeleteTransientData definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B0C0 XB1.2.1 ? PC1.2 0x0092C7C0 PC1.1 0x0093B960 PC1.0 0x0093B800 XB1.0 ?.
void CSpeedTreeRT::DeleteTransientData(void)
{
    if (m_pEngine->TransientDataIntact( ))
        m_pEngine->FreeTransientData( );
    else
        SetError("DeleteTransientData() called with no intact transient data");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::LoadTree definition

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool CSpeedTreeRT::LoadTree(const char* pFilename)
{
//#include "SpeedTree/EvalTest.h"

    bool bSuccess = false;
    unsigned char* pMemory = NULL;

    try
    {
        if (pFilename)
        {
            // Bethesda reads trees through the archive file finder instead of stdio.
            BSFile* pFile = FileFinder::GetBSFile(pFilename, NiFile::READ_ONLY, 0x2800, 1);
            if (pFile)
            {
                int nNumBytes = pFile->GetSize();
                int nErrorCode = 0;
                if (nNumBytes > 0 &&
                    nErrorCode >= 0)
                {
                    // read all of the file into memory, then pass into other Parse() function
                    pMemory = new unsigned char[nNumBytes];
                    int nBytesRead = pFile->NiBinaryStream::Read(pMemory, nNumBytes);
                    if (nBytesRead == nNumBytes)
                    {
                        bSuccess = LoadTree(pMemory, nNumBytes);

                        delete[] pMemory;
                        pMemory = NULL;
                    }
                    else
                        throw(exception(IdvFormatString("only read %d of %d from %s [%s]", nBytesRead, nNumBytes, pFilename, strerror(errno)).c_str( )));

                    delete pFile;
                }
                else
                    throw(exception(IdvFormatString("file seek failed on '%s' [%s]", pFilename, strerror(errno)).c_str( )));
            }
            else
                throw(exception(IdvFormatString("failed to load file '%s' [%s]", pFilename, strerror(errno)).c_str( )));
        }
    }

    catch (exception& cException)
    {
        pMemory = NULL;
        SetError(IdvFormatString("CSpeedTreeRT::Load Tree - %s", cException.what( )).c_str( ));
    }

    catch (...)
    {
        pMemory = NULL;
        SetError(IdvFormatString("CSpeedTreeRT::LoadTree - threw an unknown system exception").c_str( ));
    }

    return bSuccess;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::LoadTree definition

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool CSpeedTreeRT::LoadTree(const unsigned char* pBlock, unsigned int nNumBytes)
{
//lint -e537  { it's OK that this file is included twice }
//#include "SpeedTree/EvalTest.h"

    bool bSuccess = false;
    try
    {
        CTreeFileAccess cFile(pBlock, nNumBytes);
        if (m_pEngine->Parse(cFile))
        {
            if (!cFile.EndOfFile( ))
            {
                // New spt data is saved after all original format to
                // maintain backward compatibility

                bool bEndOfFile = false;
                int nToken = cFile.ParseToken( );
                do
                {
                    switch (nToken)
                    {
                    case File_BeginLightingInfo:
                        m_pLightingEngine->Parse(cFile);
                        break;
                    case File_BeginLodInfo:
                        ParseLodInfo(&cFile);
                        break;
                    case File_BeginNewWindInfo:
                        ParseWindInfo(&cFile);
                        break;
                    case File_BeginTextureCoordInfo:
                        ParseTextureCoordInfo(&cFile);
                        break;
                    case File_BeginCollisionInfo:
                        ParseCollisionObjects(&cFile);
                        break;
                    case File_BeginFrondInfo:
                        m_pFrondEngine->Parse(cFile);
                        break;
                    case File_BeginTextureControls:
                        m_pEngine->ParseTextureControls(cFile);
                        break;
                    case File_BeginFlareInfo:
                        m_pEngine->ParseFlareInfo(cFile);
                        break;
                    case File_FlareSeed:
                        m_pEngine->ParseFlareSeed(cFile);
                        break;
                    case File_LeafTransitionFactor:
                        m_fLeafTransitionFactor = cFile.ParseFloat( );
                        break;
                    case File_BeginShadowProjectionInfo:
                        ParseShadowProjectionInfo(&cFile);
                        break;
                    case File_BeginUserData:
                        ParseUserData(&cFile);
                        break;
                    case File_BeginSupplementalTexCoordInfo:
                        ParseSupplementalTexCoordInfo(&cFile);
                        break;
                    case File_SpeedWindRockScalar:
                        m_pWindEngine->SetSpeedWindRockScalar(cFile.ParseFloat( ));
                        break;
                    case File_SpeedWindRustleScalar:
                        m_pWindEngine->SetSpeedWindRustleScalar(cFile.ParseFloat( ));
                        break;
                    case File_PropagateFlexibility:
                        CIdvBranch::SetPropagateFlexibility(cFile.ParseBool( ));
                        break;
                    default:
                        bEndOfFile = true;
                    }
                    if (cFile.EndOfFile( ))
                        bEndOfFile = true;
                    else
                        nToken = cFile.ParseToken( );
                } while (!bEndOfFile);
            }

            // update all lighting data
            SetBranchLightingMethod(m_pLightingEngine->GetBranchLightingMethod( ));
            SetLeafLightingMethod(m_pLightingEngine->GetLeafLightingMethod( ));
            SetFrondLightingMethod(m_pLightingEngine->GetFrondLightingMethod( ));       

            // extract other data for later queries
            m_nBranchWindLevel = m_pEngine->GetBranchLevelForWeighting( );
            m_nFrondLevel = m_pFrondEngine->GetLevel( );

            // handle obsolete smooth_2 setting
            if (m_eLeafLodMethod == 2)
            {
                m_eLeafLodMethod = CSpeedTreeRT::LOD_SMOOTH;
                m_fLeafTransitionFactor = 0.5f;
            }

            // make matrix span match number of available matrices
            m_pWindEngine->SetLocalMatrices(0, m_pWindEngine->GetNumWindMatrices( ));

            bSuccess = true;
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::LoadTree")
    SpeedTreeCatchAll("CSpeedTreeRT::LoadTree");

    return bSuccess;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SaveTree definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned char* CSpeedTreeRT::SaveTree(unsigned int& nNumBytes, bool bSaveLeaves) const
{
    unsigned char* pData = NULL;
    try
    {
        if (m_pEngine->TransientDataIntact( ))
        {
            CTreeFileAccess cFile;
            // save original spt data
            m_pEngine->Save(cFile, bSaveLeaves);

            // save lighting info
            m_pLightingEngine->Save(cFile);

            // save lod info
            cFile.SaveToken(File_BeginLodInfo);
            cFile.SaveToken(File_LeafTransitionMethod);
            cFile.SaveInt(static_cast<int>(m_eLeafLodMethod));
            cFile.SaveToken(File_LeafTransitionRadius);
            cFile.SaveFloat(m_fLeafLodTransitionRadius);
            cFile.SaveToken(File_LeafCurveExponent);
            cFile.SaveFloat(m_fLeafLodCurveExponent);
            cFile.SaveToken(File_LeafSizeIncreaseFactor);
            cFile.SaveFloat(m_fLeafSizeIncreaseFactor);
            m_pEngine->SaveLodInfo(cFile);
            cFile.SaveToken(File_EndLodInfo);

            // save wind info
            cFile.SaveToken(File_BeginNewWindInfo);
            cFile.SaveToken(File_WindLevel);
            cFile.SaveInt(m_pEngine->GetBranchLevelForWeighting( ));
            cFile.SaveToken(File_EndNewWindInfo);

            // save texture coord info
            if (m_pEmbeddedTexCoords)
                SaveTextureCoords(&cFile);

            // save collision objects
            if (m_pCollisionObjects)
                SaveCollisionObjects(&cFile);

            // save frond info
            m_pFrondEngine->Save(cFile);

            // save extras
            m_pEngine->SaveTextureControls(cFile);
            m_pEngine->SaveFlareInfo(cFile);
            m_pEngine->SaveFlareSeed(cFile);
            cFile.SaveToken(File_LeafTransitionFactor);
            cFile.SaveFloat(m_fLeafTransitionFactor);

            // save projected shadows
            if (m_pProjectedShadow)
                m_pProjectedShadow->Save(cFile);

            // save user data
            SaveUserData(&cFile);

            // save supplemental texcoord info
            if (m_pEmbeddedTexCoords)
                SaveSupplementalTexCoordInfo(&cFile);

            // speedwind scalars
            cFile.SaveToken(File_SpeedWindRockScalar);
            cFile.SaveFloat(m_pWindEngine->GetSpeedWindRockScalar( ));
            cFile.SaveToken(File_SpeedWindRustleScalar);
            cFile.SaveFloat(m_pWindEngine->GetSpeedWindRustleScalar( ));

            // flexibility propagation
            cFile.SaveToken(File_PropagateFlexibility);
            cFile.SaveBool(CIdvBranch::GetPropagateFlexibility( ));

            // create spt formatted data
            pData = cFile.ConvertMemoryToArray(nNumBytes);
        }
        else
            SetError("cannot Save() after DeleteTransientData() is called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SaveTree")
    SpeedTreeCatchAll("CSpeedTreeRT::SaveTree");

    return pData;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetTreeSize definition
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787060 XB1.2.1 ? PC1.2 0x009283C0 PC1.1 0x00937B80 PC1.0 0x00937A10 XB1.0 ?.
void CSpeedTreeRT::GetTreeSize(float& fSize, float& fVariance) const
{
    m_pEngine->GetSize(fSize, fVariance);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetTreeSize definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B0E0 XB1.2.1 0x8269F568 PC1.2 0x0092C7E0 PC1.1 0x0093B980 PC1.0 0x0093B820 XB1.0 ?.
void CSpeedTreeRT::SetTreeSize(float fNewSize, float fNewVariance)
{
    try
    {
        if (m_pEngine->TransientDataIntact( ))
        {
            if (fNewSize > 0.0f)
                m_pEngine->SetSize(fNewSize, fNewVariance);
            else
                SetError("SetTreeSize() is only valid for size values greater than 0.0");
        }
        else
            SetError("SetTreeSize() has no effect after DeleteTransientData() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetTreeSize")
    SpeedTreeCatchAll("CSpeedTreeRT::SetTreeSize");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetSeed definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B220 XB1.2.1 0x8269F750 PC1.2 0x0092C920 PC1.1 0x0093BAA0 PC1.0 0x0093B940 XB1.0 ?.
unsigned int CSpeedTreeRT::GetSeed(void) const
{
    unsigned int nSeed = 0;
    try
    {
        if (m_pEngine->TransientDataIntact( ))
            nSeed = m_pEngine->GetSeed( );
        else
            SetError("SetTreeSize() has no effect after DeleteTransientData() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetTreeSize")
    SpeedTreeCatchAll("CSpeedTreeRT::SetTreeSize");

    return nSeed;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetTreePosition definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const float* CSpeedTreeRT::GetTreePosition(void) const
{
    const float* pPos = NULL;
    if (m_pInstanceData)
        pPos = m_pInstanceData->m_cPosition.m_afData;
    else
        pPos = m_pEngine->GetPosition( ).m_afData;

    return pPos;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetTreePosition definition
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787070 XB1.2.1 ? PC1.2 0x009283D0 PC1.1 0x00937B90 PC1.0 0x00937A20 XB1.0 ?.
void CSpeedTreeRT::SetTreePosition(float x, float y, float z)
{
    if (m_pInstanceData)
        m_pInstanceData->m_cPosition.Set(x, y, z);
    else
        m_pEngine->SetPosition(CVec3(x, y, z));
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafTargetAlphaMask definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetLeafTargetAlphaMask(unsigned char ucMask)
{
    m_ucTargetAlphaValue = ucMask;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetBranchLightingMethod definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::ELightingMethod CSpeedTreeRT::GetBranchLightingMethod(void) const
{
    return m_pLightingEngine->GetBranchLightingMethod( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetBranchLightingMethod definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B320 XB1.2.1 0x8269F938 PC1.2 0x0092CA20 PC1.1 0x0093BBB0 PC1.0 0x0093BA50 XB1.0 ?.
void CSpeedTreeRT::SetBranchLightingMethod(ELightingMethod eMethod)
{
    try
    {
        if (!m_bTreeComputed)
        {
            m_pBranchGeometry->EnableManualLighting(eMethod == LIGHT_STATIC);
            m_pLightingEngine->SetBranchLightingMethod(eMethod);
        }
        else
            SetError("SetBranchLightingMethod() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetBranchLightingMethod")
    SpeedTreeCatchAll("CSpeedTreeRT::SetBranchLightingMethod");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafLightingMethod definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::ELightingMethod CSpeedTreeRT::GetLeafLightingMethod(void) const
{
    return m_pLightingEngine->GetLeafLightingMethod( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafLightingMethod definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B440 XB1.2.1 0x8269FB18 PC1.2 0x0092CB40 PC1.1 0x0093BCB0 PC1.0 0x0093BB50 XB1.0 ?.
void CSpeedTreeRT::SetLeafLightingMethod(ELightingMethod eMethod)
{
    try
    {
        if (!m_bTreeComputed)
        {
            m_pLightingEngine->SetLeafLightingMethod(eMethod);
            m_pLeafGeometry->EnableManualLighting(eMethod == LIGHT_STATIC);
        }
        else
            SetError("SetLeafLightingMethod() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLeafLightingMethod")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLeafLightingMethod");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetStaticLightingStyle definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::EStaticLightingStyle CSpeedTreeRT::GetStaticLightingStyle(void) const
{
    return m_pLightingEngine->GetStaticLightingStyle( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetStaticLightingStyle definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetStaticLightingStyle(EStaticLightingStyle eStyle)
{
    try
    {
        if (!m_bTreeComputed)
        {
            st_assert(m_pLightingEngine);
            m_pLightingEngine->SetStaticLightingStyle(eStyle);
        }
        else
            SetError("SetStaticLightingStyle() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetStaticLightingStyle")
    SpeedTreeCatchAll("CSpeedTreeRT::SetStaticLightingStyle");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafLightingAdjustment definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float CSpeedTreeRT::GetLeafLightingAdjustment( ) const
{
    return m_pLightingEngine->GetLeafLightingAdjustment( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafLightingAdjustment definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetLeafLightingAdjustment(float fScalar)
{
    try
    {
        if (!m_bTreeComputed)
            m_pLightingEngine->SetLeafLightingAdjustment(fScalar);
        else
            SetError("SetLeafLightingAdjustment() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLeafLightingAdjustment")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLeafLightingAdjustment");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetFrondLightingMethod definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::ELightingMethod CSpeedTreeRT::GetFrondLightingMethod(void) const
{
    return m_pLightingEngine->GetFrondLightingMethod( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetFrondLightingMethod definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B560 XB1.2.1 0x8269FCF8 PC1.2 0x0092CC60 PC1.1 0x0093BDB0 PC1.0 0x0093BC50 XB1.0 ?.
void CSpeedTreeRT::SetFrondLightingMethod(ELightingMethod eMethod)
{
    try
    {
        if (!m_bTreeComputed)
        {
            m_pFrondGeometry->EnableManualLighting(eMethod == LIGHT_STATIC);
            m_pLightingEngine->SetFrondLightingMethod(eMethod);
        }
        else
            SetError("SetFrondLightingMethod() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetFrondLightingMethod")
    SpeedTreeCatchAll("CSpeedTreeRT::SetFrondLightingMethod");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLightState definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool CSpeedTreeRT::GetLightState(unsigned int nLightIndex)
{
    return CLightingEngine::GetLightState(nLightIndex);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLightState definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetLightState(unsigned int nLightIndex, bool bLightState)
{
    CLightingEngine::SetLightState(nLightIndex, bLightState);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLightAttributes definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const float* CSpeedTreeRT::GetLightAttributes(unsigned int nLightIndex)
{
    return CLightingEngine::GetLightAttributes(nLightIndex);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLightAttributes definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetLightAttributes(unsigned int nLightIndex, const float* pAttributes)
{
    try
    {
        CLightingEngine::SetLightAttributes(nLightIndex, pAttributes);
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLightAttributes")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLightAttributes");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetBranchMaterial definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const float* CSpeedTreeRT::GetBranchMaterial(void) const
{
    return m_pLightingEngine->GetBranchMaterial( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetBranchMaterial definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetBranchMaterial(const float* pBranchMaterial)
{
    try
    {
        if (!m_bTreeComputed)
            m_pLightingEngine->SetBranchMaterial(pBranchMaterial);
        else
            SetError("SetBranchMaterial() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetBranchMaterial")
    SpeedTreeCatchAll("CSpeedTreeRT::SetBranchMaterial");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafMaterial definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const float* CSpeedTreeRT::GetLeafMaterial(void) const
{
    return m_pLightingEngine->GetLeafMaterial( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafMaterial definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetLeafMaterial(const float* pLeafMaterial)
{
    try
    {
        if (!m_bTreeComputed)
            m_pLightingEngine->SetLeafMaterial(pLeafMaterial);
        else
            SetError("SetLeafMaterial() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLeafMaterial")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLeafMaterial");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetFrondMaterial definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const float* CSpeedTreeRT::GetFrondMaterial (void) const
{
    return m_pLightingEngine->GetFrondMaterial( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetFrondMaterial definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetFrondMaterial(const float* pLeafMaterial)
{
    try
    {
        if (!m_bTreeComputed)
            m_pLightingEngine->SetFrondMaterial(pLeafMaterial);
        else
            SetError("SetFrondMaterial() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetFrondMaterial")
    SpeedTreeCatchAll("CSpeedTreeRT::SetFrondMaterial");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetCamera definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B690 XB1.2.1 0x8269FF50 PC1.2 0x0092CD90 PC1.1 0x0093BEB0 PC1.0 0x0093BD50 XB1.0 ?.
void CSpeedTreeRT::GetCamera(float* pPosition, float* pDirection)
{
    if (pPosition && pDirection)
    {
        CVec3 cCameraPos, cCameraDirection;
        CTreeEngine::GetCamera(cCameraPos, cCameraDirection);

        memcpy(pPosition, cCameraPos.m_afData, 3 * sizeof(float));
        memcpy(pDirection, cCameraDirection.m_afData, 3 * sizeof(float));
    }
    else
        SetError("GetCamera() requires non-NULL position and direction values");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetCamera definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078D140 XB1.2.1 0x826A2860 PC1.2 0x0092E8F0 PC1.1 0x0093D5E0 PC1.0 0x0093D480 XB1.0 ?.
void CSpeedTreeRT::SetCamera(const float *pPosition, const float* pDirection)
{
    try
    {
        if (pPosition && pDirection)
        {
            CVec3 cOldPosition, cOldDirection;
            CTreeEngine::GetCamera(cOldPosition, cOldDirection);

            CVec3 cNewPosition(pPosition[0], pPosition[1], pPosition[2]);
            CVec3 cNewDirection(pDirection[0], pDirection[1], pDirection[2]);

            // only want to recompute billboards if necessary
            if (cOldPosition != cNewPosition ||
                cOldDirection != cNewDirection)
            {
                CTreeEngine::SetCamera(cNewPosition, cNewDirection);
                NotifyAllTreesOfEvent(STIE_CLIENT_CHANGED_CAMERA);
                CSimpleBillboard::ComputeUnitBillboard(cNewDirection.m_afData);
                NotifyAllTreesOfEvent(STIE_CLIENT_CHANGED_CAMERA);

                // determine horizontal billboard fade value
                CVec3 cAdjustedDirection;
                Assign3d(cAdjustedDirection, cNewDirection);
                float fPitch = VecRad2Deg(asinf(cAdjustedDirection[2]));

                float fPercent = 1.0f - (fPitch - m_fHorizontalFadeStartAngle) / (m_fHorizontalFadeEndAngle - m_fHorizontalFadeStartAngle);
                fPercent = __max(0.0f, fPercent);
                fPercent = __min(1.0f, fPercent);

                m_fHorizontalFadeValue = VecInterpolate(84.0f, 255.0f, fPercent);
            }
        }
        else
            SetError("SetCamera() requires non-NULL position and direction values");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetCamera")
    SpeedTreeCatchAll("CSpeedTreeRT::SetCamera");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetTime definition
// Name src: EXE. Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078D3F0 XB1.2.1 0x826A2BF0 PC1.2 0x0092EBA0 PC1.1 0x0093D840 PC1.0 0x0093D6E0 XB1.0 ?.
void CSpeedTreeRT::SetTime(float fTime)
{
    try
    {
        CWindEngine::SetTime(fTime);
        NotifyAllTreesOfEvent(STIE_CLIENT_CHANGED_WIND);
    }

    SpeedTreeCatch("CSpeedTreeRT::SetTime")
    SpeedTreeCatchAll("CSpeedTreeRT::SetTime");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ComputeWindEffects definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::ComputeWindEffects(bool bBranches, bool bLeaves, bool bFronds)
{
    try
    {
#ifdef VIBLIVION
        std::lock_guard<std::recursive_mutex> kLock(SpeedTreeInstanceLock( ));
#endif
        float fHighestLod = -1.0f;

        // branches
        if (bBranches &&
            m_pWindEngine->GetBranchWindMethod( ) == CSpeedTreeRT::WIND_CPU)
        {
            if (!m_pInstanceData && *m_pInstanceRefCount > 1)
            {
                // If this tree has instances of itself, then compute the highest LOD
                // among itself and its instances.  There's no need for more wind
                // computations than the highest LOD because all of the LODs share
                // the same vertexes.
                fHighestLod = m_pEngine->GetLod( );
                for (vector<CSpeedTreeRT*>::iterator i = m_pInstanceList->m_vInstances.begin( );
                     i != m_pInstanceList->m_vInstances.end( ); ++i)
                {
                    float fInstanceLodLevel = (*i)->GetLodLevel( );
                    if (fInstanceLodLevel > fHighestLod)
                        fHighestLod = fInstanceLodLevel;
                }

                (void) m_pBranchGeometry->ComputeWindEffect(GetDiscreteBranchLodLevel(fHighestLod));
            }
            else
                (void) m_pBranchGeometry->ComputeWindEffect(GetDiscreteBranchLodLevel(GetLodLevel( )));
        }

        // fronds
        if (bFronds &&
            m_pWindEngine->GetFrondWindMethod( ) == CSpeedTreeRT::WIND_CPU)
        {
            if (!m_pInstanceData && *m_pInstanceRefCount > 1)
            {
                // If this tree has instances of itself, then compute the highest LOD
                // among itself and its instances.  There's no need for more wind
                // computations than the highest LOD because all of the LODs share
                // the same vertexes.
                if (fHighestLod == -1.0f) // we don't need to make this calc if it was
                {                         // already done for the branches
                    fHighestLod = m_pEngine->GetLod( );
                    for (vector<CSpeedTreeRT*>::iterator i = m_pInstanceList->m_vInstances.begin( );
                         i != m_pInstanceList->m_vInstances.end( ); ++i)
                    {
                        float fInstanceLodLevel = (*i)->GetLodLevel( );
                        if (fInstanceLodLevel > fHighestLod)
                            fHighestLod = fInstanceLodLevel;
                    }
                }

                (void) m_pFrondGeometry->ComputeWindEffect(GetDiscreteFrondLodLevel(fHighestLod));
            }
            else
                (void) m_pFrondGeometry->ComputeWindEffect(GetDiscreteFrondLodLevel(GetLodLevel( )));
        }
        
        // leaves
        if (bLeaves &&
            m_pWindEngine->GetLeafWindMethod( ) == CSpeedTreeRT::WIND_CPU)
        {
            m_pLeafGeometry->Invalidate( );
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::ComputeWindEffects")
    SpeedTreeCatchAll("CSpeedTreeRT::ComputeWindEffects");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ResetLeafWindState definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::ResetLeafWindState( )
{
    m_pWindEngine->ResetLeafWindState( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafRockingState definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool CSpeedTreeRT::GetLeafRockingState(void) const
{
    return m_pWindEngine->GetLeafRockingState( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafRockingState definition
// Name src: EXE. Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007870D0 XB1.2.1 ? PC1.2 0x00928430 PC1.1 0x00937BF0 PC1.0 0x00937A80 XB1.0 ?.
void CSpeedTreeRT::SetLeafRockingState(bool bFlag) 
{
    m_pWindEngine->SetLeafRockingState(bFlag);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetNumLeafRockingGroups definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B700 XB1.2.1 0x8269FF48 PC1.2 0x0092CE00 PC1.1 0x0093BF20 PC1.0 0x0093BDC0 XB1.0 ?.
void CSpeedTreeRT::SetNumLeafRockingGroups(unsigned int nRockingGroups) 
{
    try
    {
        if (!m_bTreeComputed)
        {
            if (nRockingGroups == 0)
                nRockingGroups = 1;

            m_pEngine->SetNumLeafRockingGroups(nRockingGroups);
        }
        else
            SetError("SetNumLeafRockingGroups() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLeafRockingState")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLeafRockingState");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafWindMethod definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::EWindMethod CSpeedTreeRT::GetLeafWindMethod(void) const
{
    return m_pWindEngine->GetLeafWindMethod( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafWindMethod definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B820 XB1.2.1 0x826A0120 PC1.2 0x0092CF20 PC1.1 0x0093C020 PC1.0 0x0093BEC0 XB1.0 ?.
void CSpeedTreeRT::SetLeafWindMethod(EWindMethod eMethod) 
{
    try
    {
        if (!m_bTreeComputed)
        {
            m_pWindEngine->SetLeafWindMethod(eMethod);
            m_pLeafGeometry->EnableVertexWeighting(eMethod != WIND_NONE);
        }
        else
            SetError("SetLeafWindMethod() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLeafWindMethod")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLeafWindMethod");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetBranchWindMethod definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::EWindMethod CSpeedTreeRT::GetBranchWindMethod(void) const
{
    return m_pWindEngine->GetBranchWindMethod( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetBranchWindMethod definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078B950 XB1.2.1 0x826A0300 PC1.2 0x0092D050 PC1.1 0x0093C120 PC1.0 0x0093BFC0 XB1.0 ?.
void CSpeedTreeRT::SetBranchWindMethod(EWindMethod eMethod) 
{
    try
    {
        // Because the wind engine is optimized to only calculate the wind
        // effect for the highest visible LOD, the highest overall LOD may
        // not be calcuated.  When the wind is turned off, some of the tree
        // will be positioned according to the last wind calculation and
        // some of it may not be.  We make a call here to force it to
        // calculate the entire tree's geometry for the last wind value.

        if (!m_bTreeComputed)
        {
            if (eMethod == WIND_NONE &&
                m_pWindEngine->GetBranchWindMethod( ) == WIND_CPU)
            {
                m_pBranchGeometry->Invalidate( );
                (void) m_pBranchGeometry->ComputeWindEffect(0);
            }

            m_pWindEngine->SetBranchWindMethod(eMethod);
            m_pBranchGeometry->EnableVertexWeighting(eMethod != WIND_NONE);
            m_pBranchGeometry->SetWindMethod(eMethod);
        }
        else
            SetError("SetBranchWindMethod() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetBranchWindMethod")
    SpeedTreeCatchAll("CSpeedTreeRT::SetBranchWindMethod");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetFrondWindMethod definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CSpeedTreeRT::EWindMethod CSpeedTreeRT::GetFrondWindMethod(void) const
{
    return m_pWindEngine->GetFrondWindMethod( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetFrondWindMethod definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078BAA0 XB1.2.1 0x826A0510 PC1.2 0x0092D1A0 PC1.1 0x0093C250 PC1.0 0x0093C0F0 XB1.0 ?.
void CSpeedTreeRT::SetFrondWindMethod(EWindMethod eMethod) 
{
    try
    {
        // Because the wind engine is optimized to only calculate the wind
        // effect for the highest visible LOD, the highest overall LOD may
        // not be calcuated.  When the wind is turned off, some of the tree
        // will be positioned according to the last wind calculation and
        // some of it may not be.  We make a call here to force it to
        // calculate the entire tree's geometry for the last wind value.

        if (!m_bTreeComputed)
        {
            if (eMethod == WIND_NONE &&
                m_pWindEngine->GetFrondWindMethod( ) == WIND_CPU)
            {
                m_pFrondGeometry->Invalidate( );
                (void) m_pFrondGeometry->ComputeWindEffect(0);
            }

            m_pWindEngine->SetFrondWindMethod(eMethod);
            m_pFrondGeometry->EnableVertexWeighting(eMethod != WIND_NONE);
            m_pFrondGeometry->SetWindMethod(eMethod);
        }
        else
            SetError("SetFrondWindMethod() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetFrondWindMethod")
    SpeedTreeCatchAll("CSpeedTreeRT::SetFrondWindMethod");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetWindStrength definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float CSpeedTreeRT::GetWindStrength(void) const
{
    return m_pWindEngine->GetWindStrength( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetWindStrength definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078BBF0 XB1.2.1 0x826A0720 PC1.2 0x0092D2F0 PC1.1 0x0093C380 PC1.0 0x0093C220 XB1.0 ?.
float CSpeedTreeRT::SetWindStrength(float fNewStrength, float fOldStrength, float fFrequencyTimeOffset)
{
    float fNewFrequencyTimeShift = 0.0f;

    try
    {
        if (fNewStrength >= 0.0f)
        {
            if (fOldStrength == -1.0f)
                fOldStrength = m_pWindEngine->GetWindStrength( );
            if (fFrequencyTimeOffset == -1.0f)
                fFrequencyTimeOffset = m_pWindEngine->GetFrequencyTimeShift( );

            fNewFrequencyTimeShift = m_pWindEngine->SetWindStrength(fNewStrength, fOldStrength, fFrequencyTimeOffset);

            // invalidate geometry if CPU-based wind
            if (GetBranchWindMethod( ) == WIND_CPU &&
                m_pBranchGeometry)
                m_pBranchGeometry->Invalidate( );

            if (GetFrondWindMethod( ) == WIND_CPU &&
                m_pFrondGeometry)
                m_pFrondGeometry->Invalidate( );

            if (GetLeafWindMethod( ) == WIND_CPU ||
                m_pWindEngine->GetLeafRockingState( ))
                m_pLeafGeometry->Invalidate( );
        }
        else
            SetError("SetWindStrength() expects new wind strength >= 0.0");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetWindStrength")
    SpeedTreeCatchAll("CSpeedTreeRT::SetWindStrength");

    return fNewFrequencyTimeShift;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetWindStrengthAndLeafAngles definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetWindStrengthAndLeafAngles(float fNewStrength, const float* pRockingAngles, const float* pRustleAngles, unsigned int uiNumRockingAngles)
{
    try
    {
        if (fNewStrength >= 0.0f)
        {
            m_pWindEngine->SetWindStrengthAndLeafAngles(fNewStrength, pRockingAngles, pRustleAngles, uiNumRockingAngles);

            // invalidate geometry if CPU-based wind
            if (GetBranchWindMethod( ) == WIND_CPU &&
                m_pBranchGeometry)
                m_pBranchGeometry->Invalidate( );

            if (GetFrondWindMethod( ) == WIND_CPU &&
                m_pFrondGeometry)
                m_pFrondGeometry->Invalidate( );

            if (GetLeafWindMethod( ) == WIND_CPU ||
                m_pWindEngine->GetLeafRockingState( ))
                m_pLeafGeometry->Invalidate( );
        }
        else
            SetError("SetWindStrength() expects new wind strength >= 0.0");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetWindStrength")
    SpeedTreeCatchAll("CSpeedTreeRT::SetWindStrength");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetNumWindMatrices definition
// Name src: EXE. Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078BD80 XB1.2.1 0x826A09B0 PC1.2 0x0092D480 PC1.1 0x0093C510 PC1.0 0x0093C3B0 XB1.0 ?.
void CSpeedTreeRT::SetNumWindMatrices(int nNumMatrices)
{
    try
    {
        CWindEngine::SetNumWindMatrices(static_cast<unsigned short>(nNumMatrices));
    }

    SpeedTreeCatch("CSpeedTreeRT::SetNumWindMatrices")
    SpeedTreeCatchAll("CSpeedTreeRT::SetNumWindMatrices");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetWindMatrix definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetWindMatrix(unsigned int nMatrixIndex, const float* pMatrix)
{
    st_assert(pMatrix);
    st_assert(nMatrixIndex >= 0 && nMatrixIndex < CWindEngine::GetNumWindMatrices( ));

    try
    {
        if (!pMatrix)
            SetError("SetWindMatrix() requires a non-NULL matrix pointer");
        else if (nMatrixIndex >= CWindEngine::GetNumWindMatrices( ))
            SetError("SetWindMatrix() - matrix index out of range");
        else
        {
            CWindEngine::SetWindMatrix(static_cast<unsigned short>(nMatrixIndex), pMatrix);
            NotifyAllTreesOfEvent(STIE_CLIENT_CHANGED_WIND);
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::SetWindMatrix")
    SpeedTreeCatchAll("CSpeedTreeRT::SetWindMatrix");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLocalMatrices definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::GetLocalMatrices(unsigned int& nStartingMatrix, unsigned int& nMatrixSpan)
{
    m_pWindEngine->GetLocalMatrices(nStartingMatrix, nMatrixSpan);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLocalMatrices definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078BE70 XB1.2.1 0x826A0B60 PC1.2 0x0092D570 PC1.1 0x0093C5E0 PC1.0 0x0093C480 XB1.0 ?.
void CSpeedTreeRT::SetLocalMatrices(unsigned int nStartingMatrix, unsigned int nMatrixSpan)
{
    try
    {
        if (!m_bTreeComputed)
        {
            if (nStartingMatrix + nMatrixSpan - 1 < m_pWindEngine->GetNumWindMatrices( ))
                m_pWindEngine->SetLocalMatrices(nStartingMatrix, nMatrixSpan);
            else
                SetError("SetLocalMatrices() parameters exceed available wind matrices");
        }
        else
            SetError("SetLocalMatrices() has no effect after Compute() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLocalMatrices")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLocalMatrices");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ComputeLodLevel definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078BFB0 XB1.2.1 0x826A0D50 PC1.2 0x0092D6B0 PC1.1 0x0093C700 PC1.0 0x0093C5A0 XB1.0 ?.
void CSpeedTreeRT::ComputeLodLevel(void)
{
    try
    {
        if (m_pInstanceData)
        {
            // must activate instance's attributes, make the computation,
            // then restore the parent's attributes
            CVec3 cOldPosition = m_pEngine->GetPosition( );
            float fOldLodLevel = m_pEngine->GetLod( );

            // compute
            m_pEngine->SetPosition(m_pInstanceData->m_cPosition);
            m_pInstanceData->m_fLodLevel = m_pEngine->ComputeLod( );

            // restore
            m_pEngine->SetLod(fOldLodLevel);
            m_pEngine->SetPosition(cOldPosition);
        }
        else
            (void) m_pEngine->ComputeLod( );
    }

    SpeedTreeCatch("CSpeedTreeRT::ComputeLodLevel")
    SpeedTreeCatchAll("CSpeedTreeRT::ComputeLodLevel");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLodLevel definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007871A0 XB1.2.1 ? PC1.2 0x00928500 PC1.1 0x00937CC0 PC1.0 0x00937B50 XB1.0 ?.
float CSpeedTreeRT::GetLodLevel(void) const
{
    float fLevel = -1.0f; // default to invalid value

    if (m_pInstanceData)
        fLevel = m_pInstanceData->m_fLodLevel;
    else
        fLevel = m_pEngine->GetLod( );

    return fLevel;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLodLevel definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078C110 XB1.2.1 ? PC1.2 0x0092D810 PC1.1 0x0093C840 PC1.0 0x0093C6E0 XB1.0 ?.
void CSpeedTreeRT::SetLodLevel(float fLevel)
{
    if (fLevel >= 0.0f && fLevel <= 1.0f)
    {
        if (m_pInstanceData)
            m_pInstanceData->m_fLodLevel = fLevel;
        else
            m_pEngine->SetLod(fLevel);
    }
    else
        SetError("SetLodLevel() expects a value in the range of 0.0 to 1.0");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetDropToBillboard definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007871C0 XB1.2.1 ? PC1.2 0x00928520 PC1.1 0x00937CE0 PC1.0 0x00937B70 XB1.0 ?.
void CSpeedTreeRT::SetDropToBillboard(bool bFlag)
{
    m_bDropToBillboard = bFlag;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLodLimits definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::GetLodLimits(float& fNear, float& fFar) const
{
    m_pEngine->GetLodLimits(fNear, fFar);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLodLimits definition
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007871D0 XB1.2.1 ? PC1.2 0x00928530 PC1.1 0x00937CF0 PC1.0 0x00937B80 XB1.0 ?.
void CSpeedTreeRT::SetLodLimits(float fNear, float fFar)
{
    m_pEngine->SetLodLimits(fNear, fFar);
}

// Oblivion build: frees the leaf LOD arrays.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00787210 XB1.2.1 ? PC1.2 0x00928570 PC1.1 0x00937D20 PC1.0 0x00937BB0 XB1.0 ?.
void CSpeedTreeRT::FreeLeafLODDataArrays(void)
{
    if (m_pLeafGeometry)
        m_pLeafGeometry->FreeLODDataArrays( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetDiscreteBranchLodLevel definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787C10 XB1.2.1 0x8269B080 PC1.2 0x00928F90 PC1.1 0x00938600 PC1.0 0x00938490 XB1.0 ?.
short CSpeedTreeRT::GetDiscreteBranchLodLevel(float fLodLevel) const
{
    short sLevel = 0;
    // -1.0f passed in means to use the current interval value
    if (fLodLevel == -1.0f)
        fLodLevel = GetLodLevel( );

    int nNumLodLevels = GetNumBranchLodLevels( );
    sLevel = static_cast<short>((1.0f - fLodLevel) * nNumLodLevels);
    if (sLevel == nNumLodLevels)
        sLevel--;

    st_assert(sLevel >= 0 && sLevel < GetNumBranchLodLevels( ));
    return sLevel;
}

// Oblivion build: drops one branch geometry table.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00788FD0 XB1.2.1 ? PC1.2 0x0092A380 PC1.1 0x009395D0 PC1.0 0x00939490 XB1.0 ?.
void CSpeedTreeRT::FreeBranchColors(void)
{
    if (m_pBranchGeometry)
        m_pBranchGeometry->FreeVertexColors( );
}

// Oblivion build: drops the branch wind tables.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00789020 XB1.2.1 ? PC1.2 0x0092A3D0 PC1.1 0x00939600 PC1.0 0x009394C0 XB1.0 ?.
void CSpeedTreeRT::FreeBranchWindData(void)
{
    if (m_pBranchGeometry)
        m_pBranchGeometry->FreeVertexWindData( );
}

// Oblivion build: frees the self-shadow projection and the second texture layer of the
// branch and frond geometry once the tree is computed.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00789030 XB1.2.1 0x8269C778 PC1.2 0x0092A3E0 PC1.1 0x00939610 PC1.0 0x009394D0 XB1.0 ?.
void CSpeedTreeRT::FreeProjectedShadowData(void)
{
    if (m_pProjectedShadow)
    {
        delete m_pProjectedShadow;
        m_pProjectedShadow = NULL;
    }
    if (m_pBranchGeometry)
        m_pBranchGeometry->FreeVertexTexCoords1( );
    if (m_pFrondGeometry)
        m_pFrondGeometry->FreeVertexTexCoords1( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetDiscreteFrondLodLevel definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787C70 XB1.2.1 ? PC1.2 0x00928FF0 PC1.1 0x00938660 PC1.0 0x009384F0 XB1.0 ?.
short CSpeedTreeRT::GetDiscreteFrondLodLevel(float fLodLevel) const
{
    short sLevel = 0;
    // -1.0f passed in means to use the current interval value
    if (fLodLevel == -1.0f)
        fLodLevel = GetLodLevel( );

    int nNumLodLevels = GetNumFrondLodLevels( );
    sLevel = static_cast<short>((1.0f - fLodLevel) * nNumLodLevels);
    if (sLevel == nNumLodLevels)
        sLevel--;

    st_assert(sLevel >= 0 && sLevel < GetNumFrondLodLevels( ));
    return sLevel;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetDiscreteLeafLodLevel definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
// FUNCTION PC1.2.1 0x00787CD0 XB1.2.1 0x8269B178 PC1.2 0x00929050 PC1.1 0x009386C0 PC1.0 0x00938550 XB1.0 ?.
unsigned short CSpeedTreeRT::GetDiscreteLeafLodLevel(float fLodLevel) const
{
    unsigned short nLevel = 0;
    // -1.0f passed in means to use the current interval value
    if (fLodLevel == -1.0f)
        fLodLevel = GetLodLevel( );

    if (m_bDropToBillboard)
    {
        int nNumLodLevels = GetNumLeafLodLevels( ) + 1;
        nLevel = static_cast<unsigned short>((1.0f - fLodLevel) * nNumLodLevels);
        if (nLevel == nNumLodLevels)
            nLevel--;

        st_assert(nLevel >= 0 && nLevel < nNumLodLevels);
    }
    else
    {
        int nNumLodLevels = GetNumLeafLodLevels( );
        nLevel = static_cast<unsigned short>((1.0f - fLodLevel) * nNumLodLevels);
        if (nLevel == nNumLodLevels)
            nLevel--;

        st_assert(nLevel >= 0 && nLevel < nNumLodLevels);
    }

    return nLevel;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetNumBranchLodLevels definition
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007871F0 XB1.2.1 ? PC1.2 0x00928550 PC1.1 0x00937D00 PC1.0 0x00937B90 XB1.0 ?.
unsigned short CSpeedTreeRT::GetNumBranchLodLevels(void) const
{
    return static_cast<unsigned short>(m_pEngine->GetNumBranchLodLevels( ));
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetNumLeafLodLevels definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787200 XB1.2.1 ? PC1.2 0x00928560 PC1.1 0x00937D10 PC1.0 0x00937BA0 XB1.0 ?.
unsigned short CSpeedTreeRT::GetNumLeafLodLevels(void) const
{
    return static_cast<unsigned short>(m_pEngine->GetNumLeafLodLevels( ));
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetNumFrondLodLevels definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned short CSpeedTreeRT::GetNumFrondLodLevels(void) const
{
    return m_usNumFrondLodLevels;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::DeleteBranchGeometry definition

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007870E0 XB1.2.1 ? PC1.2 0x00928440 PC1.1 0x00937C00 PC1.0 0x00937A90 XB1.0 ?.
void CSpeedTreeRT::SetBranchDimmingScalar(float afBranchDimmingScalar)
{
    if (m_pEngine)
        m_pEngine->GetLeafInfo().m_fBranchDimmingScalar = afBranchDimmingScalar;
}

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00787100 XB1.2.1 ? PC1.2 0x00928460 PC1.1 0x00937C20 PC1.0 0x00937AB0 XB1.0 ?.
void CSpeedTreeRT::SetLeafDimmingScalar(float afLeafDimmingScalar)
{
    if (m_pEngine)
        m_pEngine->GetLeafInfo().m_fDimmingScalar = afLeafDimmingScalar;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00787120 XB1.2.1 ? PC1.2 0x00928480 PC1.1 0x00937C40 PC1.0 0x00937AD0 XB1.0 ?.
float CSpeedTreeRT::GetTrunkWidth(void) const
{
    if (m_pEngine && m_pEngine->m_pBranchGeometry)
        return m_pEngine->m_pBranchGeometry->m_fTrunkWidth;
    return 0.0f;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00787140 XB1.2.1 ? PC1.2 0x009284A0 PC1.1 0x00937C60 PC1.0 0x00937AF0 XB1.0 ?.
float CSpeedTreeRT::GetTrunkLength(void) const
{
    if (m_pEngine && m_pEngine->m_pBranchGeometry)
        return m_pEngine->m_pBranchGeometry->m_fTrunkLength;
    return 0.0f;
}

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00787160 XB1.2.1 ? PC1.2 0x009284C0 PC1.1 0x00937C80 PC1.0 0x00937B10 XB1.0 ?.
void CSpeedTreeRT::SetMinimumBudAngle(float afAngle)
{
    if (m_pEngine)
        m_pEngine->GetLeafInfo().m_fMinimumBudAngle = afAngle;
}

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00787180 XB1.2.1 ? PC1.2 0x009284E0 PC1.1 0x00937CA0 PC1.0 0x00937B30 XB1.0 ?.
void CSpeedTreeRT::SetMaximumBudAngle(float afAngle)
{
    if (m_pEngine)
        m_pEngine->GetLeafInfo().m_fMaximumBudAngle = afAngle;
}

// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078C160 XB1.2.1 ? PC1.2 0x0092D860 PC1.1 0x0093C8A0 PC1.0 0x0093C740 XB1.0 ?.
void CSpeedTreeRT::DeleteBranchGeometry(void)
{
    try
    {
        if (m_bTreeComputed &&
            m_pBranchGeometry &&
            !m_pInstanceData &&
            *m_pInstanceRefCount == 1)
        {
            delete m_pBranchGeometry;
            m_pBranchGeometry = NULL;
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::DeleteBranchGeometry")
    SpeedTreeCatchAll("CSpeedTreeRT::DeleteBranchGeometry");
}

///////////////////////////////////////////////////////////////////////
//  function RoundToNearestInt definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int RoundToNearestInt(float fValue)
{
    int nIntValue = int(fValue);
    float fDiff = fValue - nIntValue;
    if (fDiff >= 0.5f)
        ++nIntValue;

    return nIntValue;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafBillboardTable definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078C280 XB1.2.1 0x826A1190 PC1.2 0x0092D980 PC1.1 0x0093C990 PC1.0 0x0093C830 XB1.0 ?.
const float* CSpeedTreeRT::GetLeafBillboardTable(unsigned int& nEntryCount) const
{
    const float* pBillboardTable = NULL;
    try
    {
        pBillboardTable = m_pLeafGeometry->GetLeafBillboardTable(nEntryCount);
    }

    SpeedTreeCatch("CSpeedTreeRT::GetLeafBillboardTable")
    SpeedTreeCatchAll("CSpeedTreeRT::GetLeafBillboardTable");

    return pBillboardTable;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::Authorize definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::Authorize(const char* pKey)
{
    g_strKey = pKey;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::IsAuthorized definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool CSpeedTreeRT::IsAuthorized(void)
{
#ifdef FULL_VERSION
    return true;
#else
    string strFailure;
    return EvalIsValid(g_strKey, strFailure);
#endif
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetCurrentError definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const char* CSpeedTreeRT::GetCurrentError(void)
{
    return g_strError.c_str( );
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ResetError definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::ResetError(void)
{
    g_strError = "";
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetBoundingBox definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::GetBoundingBox(float* pBounds) const
{
    if (pBounds)
        memcpy(pBounds, m_pTreeSizes, 6 * sizeof(float));
    else
        SetError("GetBoundingBox() expects a non-NULL parameter");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafTriangleCount definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned int CSpeedTreeRT::GetLeafTriangleCount(float fLodLevel) const
{
    int nTriangleCount = 0;
    int nDiscreteLevel = GetDiscreteLeafLodLevel(fLodLevel);
    if (m_eLeafLodMethod == LOD_NONE)
        nDiscreteLevel = 0;
    else if (nDiscreteLevel != -1)
        nTriangleCount = m_pLeafGeometry->GetTriangleCount(nDiscreteLevel);

    return nTriangleCount;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetBranchTriangleCount definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned int CSpeedTreeRT::GetBranchTriangleCount(float fLodLevel) const
{
    unsigned int nTriangleCount = 0;
    try
    {
        int nDiscreteLevel = GetDiscreteBranchLodLevel(fLodLevel);
        if (nDiscreteLevel != -1 &&
            m_pBranchGeometry)
            nTriangleCount = m_pBranchGeometry->GetTriangleCount(static_cast<unsigned short>(nDiscreteLevel));
    }

    SpeedTreeCatch("CSpeedTreeRT::GetBranchTriangleCount")
    SpeedTreeCatchAll("CSpeedTreeRT::GetBranchTriangleCount");

    return nTriangleCount;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetFrondTriangleCount definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned int CSpeedTreeRT::GetFrondTriangleCount(float fLodLevel) const
{
    unsigned int nTriangleCount = 0;
    try
    {
        int nDiscreteLevel = GetDiscreteFrondLodLevel(fLodLevel);
        if (nDiscreteLevel != -1 &&
            m_pFrondGeometry)
            nTriangleCount = m_pFrondGeometry->GetTriangleCount(static_cast<unsigned short>(nDiscreteLevel));
    }

    SpeedTreeCatch("CSpeedTreeRT::GetFrondTriangleCount")
    SpeedTreeCatchAll("CSpeedTreeRT::GetFrondTriangleCount");

    return nTriangleCount;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ComputeLeafStaticLighting definition

// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078C370 XB1.2.1 0x826A1388 PC1.2 0x0092DA70 PC1.1 0x0093CA80 PC1.0 0x0093C920 XB1.0 ?.
void CSpeedTreeRT::ComputeLeafStaticLighting(void)
{
    try
    {
        float afBoundingBox[6];
        GetBoundingBox(afBoundingBox);
        CVec3 cTreeCenter((afBoundingBox[0] + afBoundingBox[3]) * 0.5f,
                          (afBoundingBox[1] + afBoundingBox[4]) * 0.5f,
                          (afBoundingBox[2] + afBoundingBox[5]) * 0.5f);

        vector<CBillboardLeaf*>* pLeaves = m_pEngine->GetAllLeaves( );
        m_pLightingEngine->ComputeLeafStaticLighting(cTreeCenter, pLeaves, GetNumLeafLodLevels( ));
    }

    SpeedTreeCatch("CSpeedTreeRT::ComputeLeafStaticLighting")
    SpeedTreeCatchAll("CSpeedTreeRT::ComputeLeafStaticLighting");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::NotifyAllTreesOfEvent definition

// Name src: EXE. Args src: SpeedTreeRT. Locals src: OR PDB. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078C4D0 XB1.2.1 0x826A1598 PC1.2 0x0092DBD0 PC1.1 0x0093CBB0 PC1.0 0x0093CA50 XB1.0 ?.
void CSpeedTreeRT::NotifyAllTreesOfEvent(int nMessage)
{
    try
    {
#ifdef VIBLIVION
        std::lock_guard<std::recursive_mutex> kLock(SpeedTreeInstanceLock( ));
#endif
        for (vector<CSpeedTreeRT*>::iterator i = SInstanceList::m_vUniqueTrees.begin( ); i != SInstanceList::m_vUniqueTrees.end( ); ++i)
        {
            if (nMessage == STIE_CLIENT_CHANGED_WIND)
            {
                if ((*i)->GetBranchWindMethod( ) == WIND_CPU)
                    (*i)->m_pBranchGeometry->Invalidate( );

                if ((*i)->GetFrondWindMethod( ) == WIND_CPU)
                    (*i)->m_pFrondGeometry->Invalidate( );

                if ((*i)->GetLeafWindMethod( ) == WIND_CPU ||
                    (*i)->m_pWindEngine->GetLeafRockingState( ))
                    (*i)->m_pLeafGeometry->Invalidate( );
            }
            else if (nMessage == STIE_CLIENT_CHANGED_CAMERA) // client changed camera
            {
                (*i)->m_pLeafGeometry->Invalidate( );
                (*i)->m_pSimpleBillboard->Invalidate( );
            }
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::NotifyAllTreesOfEvent")
    SpeedTreeCatchAll("CSpeedTreeRT::NotifyAllTreesOfEvent");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetError definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007895E0 XB1.2.1 ? PC1.2 0x0092AAB0 PC1.1 0x00939CA0 PC1.0 0x00939B40 XB1.0 ?.
void CSpeedTreeRT::SetError(const char* pError)
{
    g_strError = pError;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseLodInfo definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00789610 XB1.2.1 0x8269CC90 PC1.2 0x0092AAE0 PC1.1 0x00939CD0 PC1.0 0x00939B70 XB1.0 ?.
void CSpeedTreeRT::ParseLodInfo(CTreeFileAccess* pFile)
{
    int nToken = pFile->ParseToken( );
    do
    {
        switch (nToken)
        {
        case File_LeafTransitionMethod:
            m_eLeafLodMethod = static_cast<ELodMethod>(pFile->ParseInt( ));
            break;
        case File_LeafTransitionRadius:
            m_fLeafLodTransitionRadius = pFile->ParseFloat();
            break;
        case File_LeafCurveExponent:
            m_fLeafLodCurveExponent = pFile->ParseFloat( );
            break;
        case File_LeafSizeIncreaseFactor:
            m_fLeafSizeIncreaseFactor = pFile->ParseFloat( );
            break;
        case File_BeginEngineLodInfo:
            m_pEngine->ParseLodInfo(*pFile);
            break;
        default:
            throw(IdvFileError("malformed lod info"));
        }

        if (pFile->EndOfFile( ))
            throw(IdvFileError("premature end of file reached parsing new lod info"));
        else
            nToken = pFile->ParseToken( );

    } while (nToken != File_EndLodInfo);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseWindInfo definition

// Name src: SpeedTreeRT 1.6.0. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::ParseWindInfo(CTreeFileAccess* pFile)
{
    int nToken = pFile->ParseToken( );
    do
    {
        switch (nToken)
        {
        case File_WindLevel:
            m_pEngine->SetBranchLevelForWeighting(pFile->ParseInt( ));
            break;
        default:
            throw(IdvFileError("malformed new wind info"));
        }

        if (pFile->EndOfFile( ))
            throw(IdvFileError("premature end of file reached parsing new wind info"));
        else
            nToken = pFile->ParseToken( );

    } while (nToken != File_EndNewWindInfo);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseTextureCoordInfo definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007898D0 XB1.2.1 0x8269CF90 PC1.2 0x0092AE20 PC1.1 0x00939FE0 PC1.0 0x00939E80 XB1.0 ?.
void CSpeedTreeRT::ParseTextureCoordInfo(CTreeFileAccess* pFile)
{
    m_pEmbeddedTexCoords = new SEmbeddedTexCoords;

    int nToken = pFile->ParseToken( );
    do
    {
        switch (nToken)
        {
        case File_LeafTextureCoords:
        {
            m_pEmbeddedTexCoords->m_nNumLeafMaps = pFile->ParseInt( );
            if (m_pEmbeddedTexCoords->m_nNumLeafMaps > 0)
            {
                m_pEmbeddedTexCoords->m_pLeafTexCoords = new float[m_pEmbeddedTexCoords->m_nNumLeafMaps * 8];
                for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumLeafMaps; ++i)
                {
                    for (int j = 0; j < 8; ++j)
                        m_pEmbeddedTexCoords->m_pLeafTexCoords[i * 8 + j] = pFile->ParseFloat( );
                }
            }
        }
        break;
        case File_BillboardTextureCoords:
        {
            m_pEmbeddedTexCoords->m_nNumBillboards = pFile->ParseInt( );
            if (m_pEmbeddedTexCoords->m_nNumBillboards > 0)
            {
                m_pEmbeddedTexCoords->m_pBillboardTexCoords = new float[m_pEmbeddedTexCoords->m_nNumBillboards * 8];
                for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumBillboards; ++i)
                {
                    for (int j = 0; j < 8; ++j)
                    {
                        m_pEmbeddedTexCoords->m_pBillboardTexCoords[i * 8 + j] = pFile->ParseFloat( );
                        if (j % 2 && m_bTextureFlip) // flip T coordinates if necessary
                            m_pEmbeddedTexCoords->m_pBillboardTexCoords[i * 8 + j] = -m_pEmbeddedTexCoords->m_pBillboardTexCoords[i * 8 + j];
                    }
                }
            }
        }
        break;
        case File_FrondTextureCoords:
        {
            m_pEmbeddedTexCoords->m_nNumFrondMaps = pFile->ParseInt( );
            if (m_pEmbeddedTexCoords->m_nNumFrondMaps > 0)
            {
                m_pEmbeddedTexCoords->m_pFrondTexCoords = new float[m_pEmbeddedTexCoords->m_nNumFrondMaps * 8];
                for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumFrondMaps; ++i)
                {
                    for (int j = 0; j < 8; ++j)
                        m_pEmbeddedTexCoords->m_pFrondTexCoords[i * 8 + j] = pFile->ParseFloat( );
                }
            }
        }
        break;
        case File_CompositeFilename:
        {
            CIdvFilename cFile = pFile->ParseString( );
            m_pEmbeddedTexCoords->m_strCompositeFilename = cFile.NoPath( );
        }
        break;
        case File_HorizontalBillboard:
        {
            m_bHorizontalBillboard = pFile->ParseBool( );
        }
        break;
        case File_360Billboard:
        {
            m_b360Billboard = pFile->ParseBool( );
        }
        break;
        default:
            throw(IdvFileError("malformed texture coord info"));
        }

        if (pFile->EndOfFile( ))
            throw(IdvFileError("premature end of file reached parsing texture coordinate info"));
        else
            nToken = pFile->ParseToken( );

    } while (nToken != File_EndTextureCoordInfo);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetCollisionObjectCount definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787D90 XB1.2.1 ? PC1.2 0x00929110 PC1.1 0x00938750 PC1.0 0x009385E0 XB1.0 ?.
unsigned int CSpeedTreeRT::GetCollisionObjectCount( )
{
    unsigned int nCount = 0;

    if (m_pCollisionObjects)
        nCount = m_pCollisionObjects->m_vObjects.size( );

    return nCount;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetCollisionObject definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00789D40 XB1.2.1 0x8269D460 PC1.2 0x0092B290 PC1.1 0x0093A410 PC1.0 0x0093A2B0 XB1.0 ?.
void CSpeedTreeRT::GetCollisionObject(unsigned int nIndex, ECollisionObjectType& eType, float* pPosition, float* pDimensions)
{
    if (m_pCollisionObjects)
    {
        if (nIndex >= m_pCollisionObjects->m_vObjects.size( ))
            SetError(IdvFormatString("collision object index (%d) exceeds maximum index (%d)", nIndex, m_pCollisionObjects->m_vObjects.size( )).c_str( ));
        else
        {
            eType = m_pCollisionObjects->m_vObjects[nIndex].m_eType;
            memcpy(pPosition, m_pCollisionObjects->m_vObjects[nIndex].m_afPosition, 3 * sizeof(float));
            memcpy(pDimensions, m_pCollisionObjects->m_vObjects[nIndex].m_afDimensions, 3 * sizeof(float));
        }
    }
    else
        SetError("no collision objects are stored with this tree");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseCollisionObjects definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078DD10 XB1.2.1 0x826A3A08 PC1.2 0x0092F4C0 PC1.1 0x0093E180 PC1.0 0x0093E020 XB1.0 ?.
void CSpeedTreeRT::ParseCollisionObjects(CTreeFileAccess* pFile)
{
    m_pCollisionObjects = new SCollisionObjects;

    int nToken = pFile->ParseToken( );
    do
    {
        SShape sShape;
        switch (nToken)
        {
        case File_CollisionSphere:
            sShape.m_eType = CSpeedTreeRT::CO_SPHERE;
            break;
        case File_CollisionCylinder:
            sShape.m_eType = CSpeedTreeRT::CO_CYLINDER;
            break;
        case File_CollisionBox:
            sShape.m_eType = CSpeedTreeRT::CO_BOX;
            break;
        default:
            throw(IdvFileError("malformed collision object info"));
        }

        float afPosition[3];
        afPosition[0] = pFile->ParseFloat( );
        afPosition[1] = pFile->ParseFloat( );
        afPosition[2] = pFile->ParseFloat( );
        Assign3d(sShape.m_afPosition, afPosition);

        switch (sShape.m_eType)
        {
        case CSpeedTreeRT::CO_SPHERE:
            sShape.m_afDimensions[0] = pFile->ParseFloat( );    // radius
            break;
        case CSpeedTreeRT::CO_CYLINDER:
            sShape.m_afDimensions[0] = pFile->ParseFloat( );    // radius
            sShape.m_afDimensions[1] = pFile->ParseFloat( );    // height
            break;
        case CSpeedTreeRT::CO_BOX:
            sShape.m_afDimensions[0] = pFile->ParseFloat( );    // x
            sShape.m_afDimensions[1] = pFile->ParseFloat( );    // y
            sShape.m_afDimensions[2] = pFile->ParseFloat( );    // z
            break;
        default:
            throw(IdvFileError("unknown collision object type"));
        }

        m_pCollisionObjects->m_vObjects.push_back(sShape);

        if (pFile->EndOfFile( ))
            throw(IdvFileError("premature end of file reached parsing collision object info"));
        else
            nToken = pFile->ParseToken( );

    } while (nToken != File_EndCollisionInfo);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SaveTextureCoords definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SaveTextureCoords(CTreeFileAccess* pFile) const
{
    if (m_pEmbeddedTexCoords)
    {
        pFile->SaveToken(File_BeginTextureCoordInfo);

        // leaves
        pFile->SaveToken(File_LeafTextureCoords);
        pFile->SaveInt(m_pEmbeddedTexCoords->m_nNumLeafMaps);
        for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumLeafMaps; ++i)
            for (int j = 0; j < 8; ++j)
                pFile->SaveFloat(m_pEmbeddedTexCoords->m_pLeafTexCoords[i * 8 + j]);

        // billboards
        pFile->SaveToken(File_BillboardTextureCoords);
        pFile->SaveInt(m_pEmbeddedTexCoords->m_nNumBillboards);
        for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumBillboards; ++i)
            for (int k = 0; k < 8; ++k)
                pFile->SaveFloat(m_pEmbeddedTexCoords->m_pBillboardTexCoords[i * 8 + k]);

        // fronds
        pFile->SaveToken(File_FrondTextureCoords);
        pFile->SaveInt(m_pEmbeddedTexCoords->m_nNumFrondMaps);
        for (int i = 0; i < m_pEmbeddedTexCoords->m_nNumFrondMaps; ++i)
            for (int l = 0; l < 8; ++l)
                pFile->SaveFloat(m_pEmbeddedTexCoords->m_pFrondTexCoords[i * 8 + l]);

    //    pFile->SaveToken(File_CompositeFilename);
    //    pFile->SaveString(m_pEmbeddedTexCoords->m_strCompositeFilename);
    //
    //    pFile->SaveToken(File_HorizontalBillboard);
    //    pFile->SaveBool(m_bHorizontalBillboard);
    //
    //    pFile->SaveToken(File_360Billboard);
    //    pFile->SaveBool(m_b360Billboard);

        pFile->SaveToken(File_EndTextureCoordInfo);
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SaveCollisionObjects definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SaveCollisionObjects(CTreeFileAccess* pFile) const
{
    if (m_pCollisionObjects)
    {
        pFile->SaveToken(File_BeginCollisionInfo);
        for (unsigned int i = 0; i < m_pCollisionObjects->m_vObjects.size( ); ++i)
        {
            SShape& sShape = m_pCollisionObjects->m_vObjects[i];
            switch (sShape.m_eType)
            {
            case CSpeedTreeRT::CO_SPHERE:
                pFile->SaveToken(File_CollisionSphere);
                break;
            case CSpeedTreeRT::CO_CYLINDER:
                pFile->SaveToken(File_CollisionCylinder);
                break;
            case CSpeedTreeRT::CO_BOX:
                pFile->SaveToken(File_CollisionBox);
                break;
            }

            pFile->SaveFloat(sShape.m_afPosition[0]);
            pFile->SaveFloat(sShape.m_afPosition[1]);
            pFile->SaveFloat(sShape.m_afPosition[2]);

            switch (sShape.m_eType)
            {
            case CSpeedTreeRT::CO_SPHERE:
                pFile->SaveFloat(sShape.m_afDimensions[0]);  // radius
                break;
            case CSpeedTreeRT::CO_CYLINDER:
                pFile->SaveFloat(sShape.m_afDimensions[0]);  // radius
                pFile->SaveFloat(sShape.m_afDimensions[1]);  // height
                break;
            case CSpeedTreeRT::CO_BOX:
                pFile->SaveFloat(sShape.m_afDimensions[0]);  // x
                pFile->SaveFloat(sShape.m_afDimensions[1]);  // y
                pFile->SaveFloat(sShape.m_afDimensions[2]);  // z
                break;
            }
        }
        pFile->SaveToken(File_EndCollisionInfo);
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::DeleteFrondGeometry definition

// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00789EC0 XB1.2.1 0x8269D688 PC1.2 0x0092B410 PC1.1 0x0093A580 PC1.0 0x0093A420 XB1.0 ?.
void CSpeedTreeRT::DeleteFrondGeometry(void)
{
    try
    {
        if (m_bTreeComputed &&
            m_pFrondGeometry &&
            !m_pInstanceData &&
            m_pInstanceRefCount &&
            *m_pInstanceRefCount == 1)
        {
            delete m_pFrondGeometry;
            m_pFrondGeometry = NULL;
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::DeleteFrondGeometry")
    SpeedTreeCatchAll("CSpeedTreeRT::DeleteFrondGeometry");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetFrondGeometryMapIndexes definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned char* CSpeedTreeRT::GetFrondGeometryMapIndexes(int nLodLevel) const
{
    unsigned char* pMapIndexes = NULL;
    try
    {
        if (m_pFrondGeometry)
        {
            unsigned short usNumStrips = m_pFrondGeometry->GetNumStrips(static_cast<unsigned short>(nLodLevel));
            if (usNumStrips > 0)
            {
                pMapIndexes = new unsigned char[usNumStrips];

                const unsigned short* pStripLengths = m_pFrondGeometry->GetStripLengthsPointer(static_cast<unsigned short>(nLodLevel));
                const unsigned short** pStrips = const_cast<const unsigned short**>(m_pFrondGeometry->GetStripsPointer(static_cast<unsigned short>(nLodLevel)));
                const unsigned char* pTexIndices = m_pFrondGeometry->GetVertexTexIndices( );

                for (int i = 0; i < usNumStrips; ++i)
                {
                    if (pStripLengths[i] == 0)
                        pMapIndexes[i] = 0;
                    else
                        pMapIndexes[i] = pTexIndices[pStrips[i][0]];
                }
            }
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::GetFrondGeometryMapIndexes( )")
    SpeedTreeCatchAll("CSpeedTreeRT::GetFrondGeometryMapIndexes( )");

    return pMapIndexes;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetGeometry definition

// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078C6F0 XB1.2.1 0x826A18F8 PC1.2 0x0092DDF0 PC1.1 0x0093CCF0 PC1.0 0x0093CB90 XB1.0 ?.
void CSpeedTreeRT::GetGeometry(SGeometry& sGeometry, unsigned int ulBitVector, short sOverrideBranchLodValue, short sOverrideFrondLodValue, short sOverrideLeafLodValue)
{
    st_assert(m_pEngine);

    try
    {
        if (ulBitVector & SpeedTree_BranchGeometry)
            GetBranchGeometry(sGeometry, sOverrideBranchLodValue); // compute fizzle-alpha value here
        if (ulBitVector & SpeedTree_FrondGeometry)
            GetFrondGeometry(sGeometry, sOverrideFrondLodValue); // compute fizzle-alpha value here
        if (ulBitVector & SpeedTree_LeafGeometry)
            GetLeafGeometry(sGeometry, sOverrideLeafLodValue);
        if (ulBitVector & SpeedTree_BillboardGeometry)
        {
            if (m_b360Billboard && !(ulBitVector & SpeedTree_SimpleBillboardOverride))
                Get360BillboardGeometry(sGeometry, ulBitVector);
            else
                GetSimpleBillboardGeometry(sGeometry);
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::GetGeometry")
    SpeedTreeCatchAll("CSpeedTreeRT::GetGeometry");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetBranchGeometry definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
// FUNCTION PC1.2.1 0x00789FE0 XB1.2.1 0x8269D868 PC1.2 0x0092B530 PC1.1 0x0093A670 PC1.0 0x0093A510 XB1.0 ?.
void CSpeedTreeRT::GetBranchGeometry(SGeometry& sGeometry, short sOverrideLodValue)
{
    if (m_pBranchGeometry)
    {
        SGeometry::SIndexed& sBranches = sGeometry.m_sBranches;

        // get vertex attributes
        sBranches.m_usVertexCount = m_pBranchGeometry->GetVertexCount( );
        sBranches.m_pColors = m_pBranchGeometry->GetVertexColors( );
        sBranches.m_pCoords = m_pBranchGeometry->GetVertexCoords( );
        sBranches.m_pNormals = m_pBranchGeometry->GetVertexNormals( );
        sBranches.m_pBinormals = m_pBranchGeometry->GetVertexBinormals( );
        sBranches.m_pTangents = m_pBranchGeometry->GetVertexTangents( );
        sBranches.m_pTexCoords0 = m_pBranchGeometry->GetVertexTexCoords0( );
        sBranches.m_pTexCoords1 = m_pBranchGeometry->GetVertexTexCoords1( );
        sBranches.m_pWindWeights = m_pBranchGeometry->GetVertexWindWeights( );
        sBranches.m_pWindMatrixIndices = m_pBranchGeometry->GetVertexWindMatrixIndices( );

        // get indexing data
        short sLodLevel = (sOverrideLodValue == -1) ? GetDiscreteBranchLodLevel( ) : sOverrideLodValue;

        sBranches.m_nDiscreteLodLevel = sLodLevel;
        sBranches.m_usNumStrips = m_pBranchGeometry->GetNumStrips(sLodLevel);
        sBranches.m_pStripLengths = m_pBranchGeometry->GetStripLengthsPointer(sLodLevel);
        sBranches.m_pStrips = const_cast<const unsigned short**>(m_pBranchGeometry->GetStripsPointer(sLodLevel));

        // determine alpha test value
        if (m_bDropToBillboard)
        {
            unsigned short usLodStageCount = GetNumLeafLodLevels( ) + 1; // add one for billboard
            float fHighLodAlphaValue = -1.0f, fLowLodAlphaValue = -1.0f;
            short sHighLod = -1, sLowLod = -1;
            GetTransitionValues(GetLodLevel( ), usLodStageCount, m_fLeafLodTransitionRadius, m_fLeafTransitionFactor, m_fLeafLodCurveExponent,
                float(m_ucTargetAlphaValue), fHighLodAlphaValue, fLowLodAlphaValue, sHighLod, sLowLod);

            if (sHighLod == usLodStageCount - 2)
            {
                sGeometry.m_fBranchAlphaTestValue = fHighLodAlphaValue;
            }
            else if (sHighLod == usLodStageCount - 1)
            {
                sGeometry.m_fBranchAlphaTestValue = 255.0f; // completely off
                sBranches.m_nDiscreteLodLevel = -1;
            }
            else
            {
                sGeometry.m_fBranchAlphaTestValue = m_ucTargetAlphaValue;
            }
        }
        else
            sGeometry.m_fBranchAlphaTestValue = m_ucTargetAlphaValue;
    }
    else
        SetError("no branch geometry exists, possible prior call to DeleteBranchGeometry");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetFrondGeometry definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
// FUNCTION PC1.2.1 0x0078A390 XB1.2.1 0x8269DDC0 PC1.2 0x0092B8E0 PC1.1 0x0093A990 PC1.0 0x0093A830 XB1.0 ?.
void CSpeedTreeRT::GetFrondGeometry(SGeometry& sGeometry, short sOverrideLodValue)
{
    if (m_pFrondGeometry)
    {
        SGeometry::SIndexed& sFronds = sGeometry.m_sFronds;

        // get vertex attributes
        sFronds.m_usVertexCount = m_pFrondGeometry->GetVertexCount( );
        sFronds.m_pColors = m_pFrondGeometry->GetVertexColors( );
        sFronds.m_pCoords = m_pFrondGeometry->GetVertexCoords( );
        sFronds.m_pNormals = m_pFrondGeometry->GetVertexNormals( );
        sFronds.m_pBinormals = m_pFrondGeometry->GetVertexBinormals( );
        sFronds.m_pTangents = m_pFrondGeometry->GetVertexTangents( );
        sFronds.m_pTexCoords0 = m_pFrondGeometry->GetVertexTexCoords0( );
        sFronds.m_pTexCoords1 = m_pFrondGeometry->GetVertexTexCoords1( );
        sFronds.m_pWindWeights = m_pFrondGeometry->GetVertexWindWeights( );
        sFronds.m_pWindMatrixIndices = m_pFrondGeometry->GetVertexWindMatrixIndices( );

        // get indexing data
        short sLodLevel = (sOverrideLodValue == -1) ? GetDiscreteFrondLodLevel( ) : sOverrideLodValue;

        sFronds.m_nDiscreteLodLevel = sLodLevel;
        sFronds.m_usNumStrips = m_pFrondGeometry->GetNumStrips(sLodLevel);
        sFronds.m_pStripLengths = m_pFrondGeometry->GetStripLengthsPointer(sLodLevel);
        sFronds.m_pStrips = (const unsigned short**) m_pFrondGeometry->GetStripsPointer(sLodLevel);

        // determine alpha test value
        if (m_bDropToBillboard)
        {
            unsigned short usLodStageCount = GetNumLeafLodLevels( ) + 1; // add one for billboard
            float fHighLodAlphaValue = -1.0f, fLowLodAlphaValue = -1.0f;
            short sHighLod = -1, sLowLod = -1;
            GetTransitionValues(GetLodLevel( ), usLodStageCount, m_fLeafLodTransitionRadius, m_fLeafTransitionFactor, m_fLeafLodCurveExponent,
                float(m_ucTargetAlphaValue), fHighLodAlphaValue, fLowLodAlphaValue, sHighLod, sLowLod);

            if (sHighLod == usLodStageCount - 2)
                sGeometry.m_fFrondAlphaTestValue = fHighLodAlphaValue;
            else if (sHighLod == usLodStageCount - 1)
            {
                sGeometry.m_fFrondAlphaTestValue = 255.0f; // completely off
                sFronds.m_nDiscreteLodLevel = -1;
            }
            else
                sGeometry.m_fFrondAlphaTestValue = m_ucTargetAlphaValue;
        }
        else
            sGeometry.m_fFrondAlphaTestValue = m_ucTargetAlphaValue;
    }
    else
        SetError("no frond geometry exists, possible prior call to DeleteFrondGeometry");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafGeometry definition

// Name & args src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00788120 XB1.2.1 0x8269B5F0 PC1.2 0x009294A0 PC1.1 0x00938A60 PC1.0 0x009388F0 XB1.0 ?.
void CSpeedTreeRT::GetLeafGeometry(SGeometry& sGeometry, short sOverrideLeafLodValue)
{
    st_assert(m_pLeafGeometry);

    unsigned short usLeafLodCount = GetNumLeafLodLevels( );
    unsigned short usLodStageCount = usLeafLodCount + ((m_bDropToBillboard) ? 1 : 0);

    // get camera attributes for billboarding
    CVec3 cCameraPos, cCameraDirection, cAdjustedDirection;
    CTreeEngine::GetCamera(cCameraPos, cCameraDirection);

    // direction should be adjusted for application coordinate system
    Assign3d(cAdjustedDirection, cCameraDirection);
    float fAzimuth = VecRad2Deg(atan2f(cAdjustedDirection[1], cAdjustedDirection[0]));
    float fPitch = -VecRad2Deg(asinf(cAdjustedDirection[2]));

    // Oblivion build: every leaf LOD is recomputed up front, the requests below only copy the results
    for (unsigned short usLodLevel = 0; usLodLevel < GetNumLeafLodLevels( ); ++usLodLevel)
        m_pLeafGeometry->Update(sGeometry.m_sLeaves0, usLodLevel, fAzimuth, fPitch, m_fLeafSizeIncreaseFactor);

    if (sOverrideLeafLodValue > -1)
    {
        st_assert(sOverrideLeafLodValue < GetNumLeafLodLevels( ));

        // higher LOD layer only (since the app is requesting a single discrete LOD)
        m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, sOverrideLeafLodValue, fAzimuth, fPitch, m_fLeafSizeIncreaseFactor);
        sGeometry.m_sLeaves0.m_bIsActive = true;
        sGeometry.m_sLeaves0.m_fAlphaTestValue = m_ucTargetAlphaValue;

        // no LOD layer
        sGeometry.m_sLeaves1.m_bIsActive = false;
    }
    else
    {
        // LOD_SMOOTH is most common
        if (m_eLeafLodMethod == LOD_SMOOTH)
        {
            // determine alpha values for both leaf layers
            float fHighLodAlphaValue = -1.0f, fLowLodAlphaValue = -1.0f;
            short sHighLod = -1, sLowLod = -1;
            GetTransitionValues(GetLodLevel( ), usLodStageCount, m_fLeafLodTransitionRadius, m_fLeafTransitionFactor, m_fLeafLodCurveExponent,
                float(m_ucTargetAlphaValue), fHighLodAlphaValue, fLowLodAlphaValue, sHighLod, sLowLod);

            // assign higher LOD layer
            sGeometry.m_sLeaves0.m_bIsActive = (sHighLod != -1 && sHighLod < usLeafLodCount);
            if (sGeometry.m_sLeaves0.m_bIsActive)
            {
                m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, sHighLod, fAzimuth, fPitch, m_fLeafSizeIncreaseFactor);
                sGeometry.m_sLeaves0.m_fAlphaTestValue = fHighLodAlphaValue;
            }

            // assign lower LOD layer
            sGeometry.m_sLeaves1.m_bIsActive = (sLowLod != -1 && sLowLod < usLeafLodCount);
            if (sGeometry.m_sLeaves1.m_bIsActive)
            {
                m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves1, sLowLod, fAzimuth, fPitch, m_fLeafSizeIncreaseFactor);
                sGeometry.m_sLeaves1.m_fAlphaTestValue = fLowLodAlphaValue;
            }
        }
        // no LOD is active, always use highest
        else if (m_eLeafLodMethod == LOD_NONE)
        {
            // set leaf layer 0
            m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, 0, fAzimuth, fPitch, m_fLeafSizeIncreaseFactor);
            sGeometry.m_sLeaves0.m_bIsActive = true;
            sGeometry.m_sLeaves0.m_fAlphaTestValue = m_ucTargetAlphaValue;
            
            // set leaf layer 1
            sGeometry.m_sLeaves1.m_bIsActive = false;
        }
        else // assume LOD_POP (do hard transitions between LODs)
        {
            // set leaf layer 0
            unsigned short usDiscreteLodLevel = GetDiscreteLeafLodLevel( );
            if (usDiscreteLodLevel < GetNumLeafLodLevels( ))
            {
                m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, usDiscreteLodLevel, fAzimuth, fPitch, m_fLeafSizeIncreaseFactor);
                sGeometry.m_sLeaves0.m_bIsActive = true;
                sGeometry.m_sLeaves0.m_fAlphaTestValue = m_ucTargetAlphaValue;
            }
            
            // set leaf layer 1
            sGeometry.m_sLeaves1.m_bIsActive = false;
        }
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::Get360BillboardGeometry definition
// Name & args & locals src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007887A0 XB1.2.1 0x8269BD40 PC1.2 0x00929B50 PC1.1 0x00938F70 PC1.0 0x00938DD0 XB1.0 ?.
void CSpeedTreeRT::Get360BillboardGeometry(SGeometry& sGeometry, unsigned int ulBitVector)
{
    GetSimpleBillboardGeometry(sGeometry);

    // Oblivion build: the billboard count is a member, indices wrap modulo it and the chosen indices are stored
    if (sGeometry.m_sBillboard0.m_bIsActive &&
        m_usNum360Billboards)
    {
        float fFade = (sGeometry.m_sBillboard0.m_fAlphaTestValue - m_ucTargetAlphaValue) / (255.0f - m_ucTargetAlphaValue);

        // get camera attributes
        CVec3 cCameraPos, cCameraDir;
        CTreeEngine::GetCamera(cCameraPos, cCameraDir);
        cCameraDir = -cCameraDir;
        float fAzimuth = ComputeAzimuth(cCameraDir);
        if (fAzimuth < 0.0f)
            fAzimuth += 360.0f;

        // find blending/LOD values for 360 degree blending between two billboards
        float fPrimaryLodAlphaValue = -1.0f, fSecondaryLodAlphaValue = -1.0f;
        short sPrimaryLod = -1, sSecondaryLod = -1;
        unsigned short usLodStageCount = m_usNum360Billboards;
        float fLodWidth = 0.5f / usLodStageCount;
        float fLodValue = VecInterpolate(fLodWidth, 1.0f - fLodWidth, fAzimuth / 360.0f);
        GetTransitionValues(fLodValue, usLodStageCount, 0.5f / usLodStageCount, m_fLeafTransitionFactor, m_fLeafLodCurveExponent,
            float(m_ucTargetAlphaValue), fPrimaryLodAlphaValue, fSecondaryLodAlphaValue, sPrimaryLod, sSecondaryLod);

        // reverse them to account for leaf LOD reversed behavior
        sPrimaryLod = static_cast<unsigned short>((m_usNum360Billboards - sPrimaryLod) - 1);
        sSecondaryLod = static_cast<unsigned short>((m_usNum360Billboards - sSecondaryLod) - 1);

        // wrap index values
        while (sPrimaryLod >= usLodStageCount)
            sPrimaryLod -= usLodStageCount;
        while (sSecondaryLod >= usLodStageCount)
            sSecondaryLod -= usLodStageCount;

        if (ulBitVector & SpeedTree_Nearest360Override)
        {
            sGeometry.m_sBillboard0.m_bIsActive = true;

            // which billboard is dominant?
            if (fPrimaryLodAlphaValue < fSecondaryLodAlphaValue)
            {
                sGeometry.m_sBillboard0.m_pTexCoords = m_pEmbeddedTexCoords->m_pBillboardTexCoords + sPrimaryLod * 8;
                sGeometry.m_sBillboard0.m_fAlphaTestValue = VecInterpolate(float(m_ucTargetAlphaValue), 255.0f, fFade);
            }
            else
            {
                sGeometry.m_sBillboard0.m_pTexCoords = m_pEmbeddedTexCoords->m_pBillboardTexCoords + sSecondaryLod * 8;
                sGeometry.m_sBillboard0.m_fAlphaTestValue = VecInterpolate(float(m_ucTargetAlphaValue), 255.0f, fFade);
            }
            sGeometry.m_sBillboard1.m_bIsActive = false;
        }
        else
        {
            if (m_pEmbeddedTexCoords)
                sGeometry.m_sBillboard0.m_pTexCoords = m_pEmbeddedTexCoords->m_pBillboardTexCoords + sPrimaryLod * 8;
            else
                sGeometry.m_sBillboard0.m_pTexCoords = NULL;
            sGeometry.m_sBillboard0.m_sBillboardIndex = sPrimaryLod;
            sGeometry.m_sBillboard1.m_pCoords = sGeometry.m_sBillboard0.m_pCoords;
            sGeometry.m_sBillboard0.m_fAlphaTestValue = VecInterpolate(fPrimaryLodAlphaValue, 255.0f, fFade);

            if (m_pEmbeddedTexCoords)
                sGeometry.m_sBillboard1.m_pTexCoords = m_pEmbeddedTexCoords->m_pBillboardTexCoords + sSecondaryLod * 8;
            else
                sGeometry.m_sBillboard1.m_pTexCoords = NULL;
            sGeometry.m_sBillboard1.m_sBillboardIndex = sSecondaryLod;
            sGeometry.m_sBillboard1.m_bIsActive = true;
            sGeometry.m_sBillboard1.m_fAlphaTestValue = VecInterpolate(fSecondaryLodAlphaValue, 255.0f, fFade);
        }
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetSimpleBillboardGeometry definition
// Name & args & locals src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00788430 XB1.2.1 0x8269B928 PC1.2 0x009297B0 PC1.1 0x00938D00 PC1.0 0x00938B90 XB1.0 ?.
void CSpeedTreeRT::GetSimpleBillboardGeometry(SGeometry& sGeometry)
{
    // determine alpha test value and visibility
    if (m_bDropToBillboard)
    {
        unsigned short usLodStageCount = GetNumLeafLodLevels( ) + 1; // add one for billboard
        float fHighLodAlphaValue = -1.0f, fLowLodAlphaValue = -1.0f;
        short sHighLod = -1, sLowLod = -1;
        GetTransitionValues(GetLodLevel( ), usLodStageCount, m_fLeafLodTransitionRadius, m_fLeafTransitionFactor, m_fLeafLodCurveExponent,
            float(m_ucTargetAlphaValue), fHighLodAlphaValue, fLowLodAlphaValue, sHighLod, sLowLod);

        // determine if either leaf LOD level should be a billboard
        sGeometry.m_sBillboard0.m_fAlphaTestValue = -1.0f;
        if (sHighLod == usLodStageCount - 1)
            sGeometry.m_sBillboard0.m_fAlphaTestValue = fHighLodAlphaValue;
        else if (sLowLod == usLodStageCount - 1)
            sGeometry.m_sBillboard0.m_fAlphaTestValue = fLowLodAlphaValue;

        // setup first billboard layer
        sGeometry.m_sBillboard0.m_bIsActive = (sGeometry.m_sBillboard0.m_fAlphaTestValue != -1.0f);
        sGeometry.m_sBillboard0.m_sBillboardIndex = 0;
        if (sGeometry.m_sBillboard0.m_bIsActive)
        {
            // find appropriate coordinates
            #ifdef UPVECTOR_POS_Z
                sGeometry.m_sBillboard0.m_pCoords = m_pSimpleBillboard->GetBillboardCoords(m_pTreeSizes[STS_BB_SIZE], m_pTreeSizes[STS_MAX_BOX + 2]);
            #else
                sGeometry.m_sBillboard0.m_pCoords = m_pSimpleBillboard->GetBillboardCoords(m_pTreeSizes[STS_BB_SIZE], fabs(m_pTreeSizes[STS_MAX_BOX + 1]));
            #endif

            // assign texture coordinates - the 0 (zero) can be a billboard index ranging from
            // zero to m_pEmbeddedTexCoords->m_nNumBillboards - 1
            if (m_pEmbeddedTexCoords)
                sGeometry.m_sBillboard0.m_pTexCoords = m_pEmbeddedTexCoords->m_pBillboardTexCoords + 0 * 8;
            else
                sGeometry.m_sBillboard0.m_pTexCoords = NULL;
        }

        // second billboard layer is always off for simple billboard
        sGeometry.m_sBillboard1.m_bIsActive = false;
        sGeometry.m_sBillboard1.m_sBillboardIndex = 0;

        // horizontal billboard
        if (m_bHorizontalBillboard)
        {
            // always the plane that bisects the bounding box (computed once at initialization)
            sGeometry.m_sHorizontalBillboard.m_pCoords = m_afHorizontalCoords;

            // the horizontal billboard is always the last billboard in the billboard sequence
            if (m_pEmbeddedTexCoords)
                sGeometry.m_sHorizontalBillboard.m_pTexCoords = m_pEmbeddedTexCoords->m_pBillboardTexCoords + (m_pEmbeddedTexCoords->m_nNumBillboards - 1) * 8;
            else
                sGeometry.m_sHorizontalBillboard.m_pTexCoords = NULL;
            sGeometry.m_sHorizontalBillboard.m_fAlphaTestValue = sGeometry.m_sBillboard0.m_fAlphaTestValue;
            sGeometry.m_sHorizontalBillboard.m_bIsActive = sGeometry.m_sHorizontalBillboard.m_fAlphaTestValue >= 0.0f;

            // compute the alpha fade value based on the camera angle
            sGeometry.m_sHorizontalBillboard.m_fAlphaTestValue = m_fHorizontalFadeValue;
            sGeometry.m_sHorizontalBillboard.m_sBillboardIndex = 0;
        }
        else
        {
            sGeometry.m_sHorizontalBillboard.m_bIsActive = false;
            sGeometry.m_sHorizontalBillboard.m_sBillboardIndex = 0;
        }
    }
    else
    {
        sGeometry.m_sBillboard0.m_bIsActive = false;
        sGeometry.m_sBillboard1.m_bIsActive = false;
        sGeometry.m_sHorizontalBillboard.m_bIsActive = false;
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetTransitionValues definition
//
//  Given the function parameters, this function will return by reference
//  two values that are used for alpha test fading between two discrete LODs.
//
//      fLodLevel               current LOD level, 0.0 = low, 1.0 = high
//      usLodCount              number of discrete LOD levels
//      fOverlapRadius          in LOD units (0.0, 1.0) amount of overlap between two neighboring LODs
//      fTransitionFactor       (0.0, 0.5) point at which overlap occurs
//      fHighValue              alpha value for higher LOD (0, 255)
//      fLowValue               alpha value for lower LOD (0, 255)
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787220 XB1.2.1 0x8269A770 PC1.2 0x00928580 PC1.1 0x00937D30 PC1.0 0x00937BC0 XB1.0 ?.
void CSpeedTreeRT::GetTransitionValues(float fLodLevel, unsigned short usLodCount, float fOverlapRadius,
                                       float fTransitionFactor, float fCurveExponent, float fTargetAlphaValue,
                                       float& fHighValue, float& fLowValue, short& sHighLod, short& sLowLod)
{
    float fLodWidth = 1.0f / usLodCount;
    unsigned short usDiscreteTransitionPoint = static_cast<unsigned short>(RoundToNearestInt((1.0f - fLodLevel) / fLodWidth));
    float fDistanceToTransitionPoint = (1.0f - fLodLevel) - usDiscreteTransitionPoint * fLodWidth;

    // check to see if there is no overlap
    if (usDiscreteTransitionPoint == 0 ||
        usDiscreteTransitionPoint == usLodCount ||
        fabs(fDistanceToTransitionPoint) > fOverlapRadius)
    {
        // high LOD
        fHighValue = fTargetAlphaValue;
        sHighLod = static_cast<short>((1.0f - fLodLevel) * usLodCount);
        sHighLod = __min(sHighLod, static_cast<short>(usLodCount - 1));

        // low LOD (inactive)
        fLowValue = 255.0f;
        sLowLod = -1;
    }
    else // yes there is an overlap, so two factors are needed
    {
        // transition stage ranges from 0.0 (high LOD side) to 1.0 (low LOD side)
        float fTransitionStage = 1.0f - (fOverlapRadius - fDistanceToTransitionPoint) / (2.0f * fOverlapRadius);

        // high LOD
        float fAmountOfHigh = 1.0f - (fTransitionStage - fTransitionFactor) / (1.0f - fTransitionFactor);
        fAmountOfHigh = __min(fAmountOfHigh, 1.0f); // cap at 1.0
        sHighLod = usDiscreteTransitionPoint - 1;
        fHighValue = VecInterpolate(fTargetAlphaValue, 255.0f, powf((1.0f - fAmountOfHigh), fCurveExponent));

        // low LOD
        float fAmountOfLow = fTransitionStage / (1.0f - fTransitionFactor);
        fAmountOfLow = __min(fAmountOfLow, 1.0f); // cap at 1.0
        sLowLod = usDiscreteTransitionPoint;
        fLowValue = VecInterpolate(fTargetAlphaValue, 255.0f, powf((1.0f - fAmountOfLow), fCurveExponent));
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetLeafLodSizeAdjustments definition

// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078A740 XB1.2.1 0x8269E318 PC1.2 0x0092BC90 PC1.1 0x0093ACB0 PC1.0 0x0093AB50 XB1.0 ?.
const float* CSpeedTreeRT::GetLeafLodSizeAdjustments(void)
{
    try
    {
        if (!m_pLeafLodSizeFactors)
        {
            int nNumLods = GetNumLeafLodLevels( );
            m_pLeafLodSizeFactors = new float[nNumLods];
            for (int i = 0; i < nNumLods; ++i)
                m_pLeafLodSizeFactors[i] = (nNumLods > 0) ? 1.0f + m_fLeafSizeIncreaseFactor * float(i) : 1.0f;
        }
    }

    SpeedTreeCatch("CSpeedTreeRT::GetLeafLodSizeAdjustments")
    SpeedTreeCatchAll("CSpeedTreeRT::GetLeafLodSizeAdjustments");

    return m_pLeafLodSizeFactors;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseShadowProjectionInfo definition
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787400 XB1.2.1 0x8269A940 PC1.2 0x00928760 PC1.1 0x00937EE0 PC1.0 0x00937D70 XB1.0 ?.
void CSpeedTreeRT::ParseShadowProjectionInfo(CTreeFileAccess* pFile)
{
    m_pProjectedShadow = new CProjectedShadow;

    m_pProjectedShadow->Parse(*pFile);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ComputeSelfShadowTexCoords definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787480 XB1.2.1 0x8269A9A0 PC1.2 0x009287E0 PC1.1 0x00937F50 PC1.0 0x00937DE0 XB1.0 ?.
void CSpeedTreeRT::ComputeSelfShadowTexCoords(void)
{
    if (m_pBranchGeometry &&
        m_pFrondGeometry &&
        m_pProjectedShadow)
    {
        // compute the radius of the circumscribing sphere
        CVec3 cMin(m_pTreeSizes[0], m_pTreeSizes[1], m_pTreeSizes[2]), cMax(m_pTreeSizes[3], m_pTreeSizes[4], m_pTreeSizes[5]);
        float fRadius = cMin.Distance(cMax) * 0.5f;

        // compute the center
        CVec3 cCenter = (cMin + cMax) * 0.5f;
        
        if (m_pEmbeddedTexCoords)
        {
            // compute branch tex coords
            m_pProjectedShadow->ComputeTexCoords(m_pBranchGeometry, cCenter, fRadius, m_pEmbeddedTexCoords->m_afShadowTexCoords);

            // compute frond tex coords
            m_pProjectedShadow->ComputeTexCoords(m_pFrondGeometry, cCenter, fRadius, m_pEmbeddedTexCoords->m_afShadowTexCoords);
        }
        else
        {
            // compute branch tex coords
            m_pProjectedShadow->ComputeTexCoords(m_pBranchGeometry, cCenter, fRadius);

            // compute frond tex coords
            m_pProjectedShadow->ComputeTexCoords(m_pFrondGeometry, cCenter, fRadius);
        }
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetTextures definition
// Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078A890 XB1.2.1 0x8269E550 PC1.2 0x0092BDE0 PC1.1 0x0093ADE0 PC1.0 0x0093AC80 XB1.0 ?.
void CSpeedTreeRT::GetTextures(CSpeedTreeRT::STextures& sTextures) const
{
    try
    {
        // branch
        sTextures.m_pBranchTextureFilename = m_pEngine->GetBranchTextureFilename( ).c_str( );

        // leaves
        const vector<SIdvLeafTexture>& vLeaves = m_pEngine->GetLeafTextures( );
        sTextures.m_uiLeafTextureCount = vLeaves.size( );
        if (sTextures.m_uiLeafTextureCount > 0)
        {
            sTextures.m_pLeafTextureFilenames = new const char*[sTextures.m_uiLeafTextureCount];

            for (unsigned int i = 0; i < vLeaves.size( ); ++i)
                sTextures.m_pLeafTextureFilenames[i] = vLeaves[i].m_strFilename.c_str( );
        }
        else
            sTextures.m_pLeafTextureFilenames = NULL;

        // fronds
        sTextures.m_uiFrondTextureCount = m_pFrondEngine->GetTextureCount( );
        if (sTextures.m_uiFrondTextureCount > 0)
        {
            sTextures.m_pFrondTextureFilenames = new const char*[sTextures.m_uiFrondTextureCount];
            for (unsigned int i = 0; i < sTextures.m_uiFrondTextureCount; ++i)
                sTextures.m_pFrondTextureFilenames[i] = m_pFrondEngine->GetTextureFilename(i);
        }
        else
            sTextures.m_pFrondTextureFilenames = NULL;

        // self shadow
        if (m_pProjectedShadow)
            sTextures.m_pSelfShadowFilename = m_pProjectedShadow->GetSelfShadowFilename( );

        // composite
        if (m_pEmbeddedTexCoords)
            sTextures.m_pCompositeFilename = m_pEmbeddedTexCoords->m_strCompositeFilename.c_str( );
    }

    SpeedTreeCatch("CSpeedTreeRT::GetTextures")
    SpeedTreeCatchAll("CSpeedTreeRT::GetTextures");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafTextureCoords definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetLeafTextureCoords(unsigned int nLeafMapIndex, const float* pTexCoords)
{
    st_assert(m_pEngine);
    st_assert(nLeafMapIndex >= 0);
    st_assert(pTexCoords);
    st_assert(m_pLeafGeometry);

    try
    {
        st_assert(nLeafMapIndex < m_pEngine->GetLeafTextures( ).size( ));
        m_pLeafGeometry->SetTextureCoords(nLeafMapIndex, pTexCoords);
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLeafTextureCoords")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLeafTextureCoords");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetFrondTextureCoords definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetFrondTextureCoords(unsigned int nFrondMapIndex, const float* pTexCoords)
{
    try
    {
        if (m_pFrondGeometry &&
            pTexCoords)
            m_pFrondEngine->SetTextureCoords(m_pFrondGeometry, nFrondMapIndex, pTexCoords, m_bTextureFlip);
    }

    SpeedTreeCatch("CSpeedTreeRT::SetFrondTextureCoords")
    SpeedTreeCatchAll("CSpeedTreeRT::SetFrondTextureCoords");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SaveUserData definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SaveUserData(CTreeFileAccess* pFile) const
{
    if (m_pUserData)
    {
        pFile->SaveToken(File_BeginUserData);

        pFile->SaveToken(File_UserData);
        pFile->SaveString(string(m_pUserData));

        pFile->SaveToken(File_EndUserData);
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseUserData definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00788DA0 XB1.2.1 0x8269C468 PC1.2 0x0092A120 PC1.1 0x00939420 PC1.0 0x009392B0 XB1.0 ?.
void CSpeedTreeRT::ParseUserData(CTreeFileAccess* pFile)
{
    int nToken = pFile->ParseToken( );
    do
    {
        switch (nToken)
        {
        case File_UserData:
            m_pUserData = CopyUserData(pFile->ParseString( ).c_str( ));
            break;
        }
        nToken = pFile->ParseToken( );

    } while (nToken != File_EndUserData);
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetUserData definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007875C0 XB1.2.1 ? PC1.2 0x00928920 PC1.1 0x009380C0 PC1.0 0x00937F50 XB1.0 ?.
const char* CSpeedTreeRT::GetUserData(void) const
{
    return m_pUserData;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetupHorizontalBillboard definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetupHorizontalBillboard(void)
{
    // Oblivion's build has no m_pEmbeddedTexCoords check here.
    if (m_bHorizontalBillboard)
    {
        float afMin[3];;
        Assign3d(afMin, m_pTreeSizes + 0);
        float afMax[3];
        Assign3d(afMax, m_pTreeSizes + 3);

        float fHalfHeight = (afMin[2] + afMax[2]) * 0.5f;

        // ccw from max x, max y to match the stored tex coords
        //m_afHorizontalCoords[0] = m_pTreeSizes[3];
        //m_afHorizontalCoords[1] = m_pTreeSizes[4];
        //m_afHorizontalCoords[2] = fHalfHeight;
        Assign3d(m_afHorizontalCoords + 0, CVec3(afMax[0], afMax[1], fHalfHeight));

        //m_afHorizontalCoords[3] = m_pTreeSizes[0];
        //m_afHorizontalCoords[4] = m_pTreeSizes[4];
        //m_afHorizontalCoords[5] = fHalfHeight;
        Assign3d(m_afHorizontalCoords + 3, CVec3(afMin[0], afMax[1], fHalfHeight));

        //m_afHorizontalCoords[6] = m_pTreeSizes[0];
        //m_afHorizontalCoords[7] = m_pTreeSizes[1];
        //m_afHorizontalCoords[8] = fHalfHeight;
        Assign3d(m_afHorizontalCoords + 6, CVec3(afMin[0], afMin[1], fHalfHeight));

        //m_afHorizontalCoords[9] = m_pTreeSizes[3];
        //m_afHorizontalCoords[10] = m_pTreeSizes[1];
        //m_afHorizontalCoords[11] = fHalfHeight;
        Assign3d(m_afHorizontalCoords + 9, CVec3(afMax[0], afMin[1], fHalfHeight));
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::GetTextureFlip definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787680 XB1.2.1 0x8269AB30 PC1.2 0x009289E0 PC1.1 0x00938150 PC1.0 0x00937FE0 XB1.0 ?.
bool CSpeedTreeRT::GetTextureFlip(void)
{
    return m_bTextureFlip;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetTextureFlip definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00787690 XB1.2.1 ? PC1.2 0x009289F0 PC1.1 0x00938160 PC1.0 0x00937FF0 XB1.0 ?.
void CSpeedTreeRT::SetTextureFlip(bool bFlag)
{
    m_bTextureFlip = bFlag;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::CopyUserData definition
//
//  unsigned int uiSize does NOT include the null terminator

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
char* CSpeedTreeRT::CopyUserData(const char* pOrig)
{
    int nLength = strlen(pOrig);

    char* pCopy = new char[nLength + 1];
    memcpy(pCopy, pOrig, nLength + 1);

    return pCopy;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetBranchTextureFilename definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetBranchTextureFilename(const char* pFilename)
{
    st_assert(m_pEngine);

    try
    {
        if (m_pEngine->TransientDataIntact( ))
            m_pEngine->SetBranchTextureFilename(pFilename);
        else
            SetError("SetBranchTextureFilename() has no effect after DeleteTransientData() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetBranchTextureFilename")
    SpeedTreeCatchAll("CSpeedTreeRT::SetBranchTextureFilename");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetLeafTextureFilename definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetLeafTextureFilename(unsigned int nLeafMapIndex, const char* pFilename)
{
    st_assert(m_pEngine);

    try
    {
        if (m_pEngine->TransientDataIntact( ))
            m_pEngine->SetLeafTextureFilename(nLeafMapIndex, pFilename);
        else
            SetError("SetLeafTextureFilename() has no effect after DeleteTransientData() has been called");
    }

    SpeedTreeCatch("CSpeedTreeRT::SetLeafTextureFilename")
    SpeedTreeCatchAll("CSpeedTreeRT::SetLeafTextureFilename");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SetFrondTextureFilename definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetFrondTextureFilename(unsigned int nFrondMapIndex, const char* pFilename)
{
    st_assert(m_pFrondEngine);

    try
    {
        m_pFrondEngine->SetTextureFilename(nFrondMapIndex, pFilename);
    }

    SpeedTreeCatch("CSpeedTreeRT::SetFrondTextureFilename")
    SpeedTreeCatchAll("CSpeedTreeRT::SetFrondTextureFilename");
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::SaveSupplementalTexCoordInfo definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SaveSupplementalTexCoordInfo(CTreeFileAccess* pFile) const
{
    if (m_pEmbeddedTexCoords)
    {
        pFile->SaveToken(File_BeginSupplementalTexCoordInfo);

        pFile->SaveToken(File_SupplementalCompositeFilename);
        pFile->SaveString(m_pEmbeddedTexCoords->m_strCompositeFilename);

        pFile->SaveToken(File_SupplementalHorizontalBillboard);
        pFile->SaveBool(m_bHorizontalBillboard);

        pFile->SaveToken(File_Supplemental360Billboard);
        pFile->SaveBool(m_b360Billboard);

        pFile->SaveToken(File_SupplementalShadowTexCoords);
        for (int i = 0; i < 8; ++i)
            pFile->SaveFloat(m_pEmbeddedTexCoords->m_afShadowTexCoords[i]);

        pFile->SaveToken(File_EndSupplementalTexCoordInfo);
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseSupplementalTexCoordInfo definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078AB60 XB1.2.1 0x8269E8F0 PC1.2 0x0092C0B0 PC1.1 0x0093B020 PC1.0 0x0093AEC0 XB1.0 ?.
void CSpeedTreeRT::ParseSupplementalTexCoordInfo(CTreeFileAccess* pFile)
{
    if (m_pEmbeddedTexCoords)
    {
        int nToken = pFile->ParseToken( );
        do
        {
            switch (nToken)
            {
            case File_SupplementalCompositeFilename:
            {
                CIdvFilename cFile = pFile->ParseString( );
                m_pEmbeddedTexCoords->m_strCompositeFilename = cFile.NoPath( );
            }
            break;
            case File_SupplementalHorizontalBillboard:
            {
                m_bHorizontalBillboard = pFile->ParseBool( );
            }
            break;
            case File_Supplemental360Billboard:
            {
                m_b360Billboard = pFile->ParseBool( );
            }
            break;
            case File_SupplementalShadowTexCoords:
            {
                for (int i = 0; i < 8; ++i)
                    m_pEmbeddedTexCoords->m_afShadowTexCoords[i] = pFile->ParseFloat( );
            }
            break;
            default:
                throw(IdvFileError("malformed texture coord info"));
            }

            if (pFile->EndOfFile( ))
                throw(IdvFileError("premature end of file reached parsing texture coordinate info"));
            else
                nToken = pFile->ParseToken( );

        } while (nToken != File_EndSupplementalTexCoordInfo);
    }
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseSupplementalTexCoordInfo definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::SetHorzBillboardFadeAngles(float fStart, float fEnd)
{
    m_fHorizontalFadeStartAngle = fStart;
    m_fHorizontalFadeEndAngle = fEnd;
}

///////////////////////////////////////////////////////////////////////
//  CSpeedTreeRT::ParseSupplementalTexCoordInfo definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CSpeedTreeRT::GetHorzBillboardFadeAngles(float& fStart, float& fEnd)
{
    fStart = m_fHorizontalFadeStartAngle;
    fEnd = m_fHorizontalFadeEndAngle;
}

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00786E90 XB1.2.1 ? PC1.2 0x009281F0 PC1.1 0x009379C0 PC1.0 0x00937850 XB1.0 ?.

// FUNCTION PC1.2.1 0x00788FA0 XB1.2.1 ? PC1.2 0x0092A350 PC1.1 0x0054BB10 PC1.0 0x00939460 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007876C0 XB1.2.1 ? PC1.2 0x00928A40 PC1.1 0x00938190 PC1.0 0x00938020 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007876F0 XB1.2.1 ? PC1.2 0x00928A70 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00787740 XB1.2.1 0x8269ABC8 PC1.2 0x00928AC0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00788630 XB1.2.1 ? PC1.2 0x009299E0 PC1.1 0x00938F10 PC1.0 0x00938DA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00788660 XB1.2.1 ? PC1.2 0x00929A10 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00788B60 XB1.2.1 ? PC1.2 0x00929EB0 PC1.1 0x00938EE0 PC1.0 0x00938D70 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00788AE0 XB1.2.1 ? PC1.2 0x00929E80 PC1.1 0x00939220 PC1.0 0x00939080 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00788E90 XB1.2.1 ? PC1.2 0x0092A210 PC1.1 0x00939540 PC1.0 0x009393D0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00788ED0 XB1.2.1 ? PC1.2 0x0092A280 PC1.1 0x009355C0 PC1.0 0x00935400 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x009CB510 XB1.2.1 ? PC1.2 0x009D4180 PC1.1 0x00996970 PC1.0 0x00996690 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007878F0 XB1.2.1 ? PC1.2 0x00928C70 PC1.1 0x009382D0 PC1.0 0x00938160 XB1.0 ?.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0078DF90 XB1.2.1 0x826A3C18 PC1.2 0x0092F740 PC1.1 0x0093E400 PC1.0 0x0093E2A0 XB1.0 ?.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0078E310 XB1.2.1 0x826A40D8 PC1.2 0x0092FAC0 PC1.1 0x0093E760 PC1.0 0x0093E600 XB1.0 ?.

// FUNCTION PC1.2.1 0x0078D6A0 XB1.2.1 0x826A3068 PC1.2 0x0092EE50 PC1.1 0x0093DA90 PC1.0 0x0093D930 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00788720 XB1.2.1 0x8269BC10 PC1.2 0x00929AD0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007875D0 XB1.2.1 0x826A1390 PC1.2 0x00928930 PC1.1 0x009380D0 PC1.0 0x00937F60 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007897B0 XB1.2.1 0x8269CEB0 PC1.2 0x0092AD00 PC1.1 0x00939ED0 PC1.0 0x00939D70 XB1.0 ?.

// Bethesda geometry query: billboard and branch fades plus the leaf LOD layers
// for an explicit LOD level, without recomputing the leaf cache.
// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00787DC0 XB1.2.1 0x8269B280 PC1.2 0x00929140 PC1.1 0x00938780 PC1.0 0x00938610 XB1.0 ?.
void CSpeedTreeRT::GetBSGeometryLODData(SGeometry& sGeometry, float afLODlevel)
{
    CSpeedTreeRT* pTree = this;
    unsigned short usLeafLodCount = pTree->GetNumLeafLodLevels( );
    unsigned short usLodStageCount = usLeafLodCount + ((CSpeedTreeRT::m_bDropToBillboard) ? 1 : 0);

    float fHighLodAlphaValue = -1.0f, fLowLodAlphaValue = -1.0f;
    short sHighLod = -1, sLowLod = -1;
    CSpeedTreeRT::GetTransitionValues(afLODlevel, usLodStageCount, pTree->m_fLeafLodTransitionRadius, pTree->m_fLeafTransitionFactor,
        pTree->m_fLeafLodCurveExponent, float(pTree->m_ucTargetAlphaValue), fHighLodAlphaValue, fLowLodAlphaValue, sHighLod, sLowLod);

    if (CSpeedTreeRT::m_bDropToBillboard)
    {
        sGeometry.m_sBillboard0.m_fAlphaTestValue = -1.0f;
        if (sHighLod == usLodStageCount - 1)
            sGeometry.m_sBillboard0.m_fAlphaTestValue = fHighLodAlphaValue;
        else if (sLowLod == usLodStageCount - 1)
            sGeometry.m_sBillboard0.m_fAlphaTestValue = fLowLodAlphaValue;
        sGeometry.m_sBillboard0.m_bIsActive = (sGeometry.m_sBillboard0.m_fAlphaTestValue != -1.0f);
    }
    else
        sGeometry.m_sBillboard0.m_bIsActive = false;

    if (afLODlevel < 0.0f)
        return;

    if (CSpeedTreeRT::m_bDropToBillboard)
    {
        if (sHighLod == usLodStageCount - 2)
            sGeometry.m_fBranchAlphaTestValue = fHighLodAlphaValue;
        else if (sHighLod == usLodStageCount - 1)
            sGeometry.m_fBranchAlphaTestValue = 255.0f;
        else
            sGeometry.m_fBranchAlphaTestValue = pTree->m_ucTargetAlphaValue;
    }
    else
        sGeometry.m_fBranchAlphaTestValue = pTree->m_ucTargetAlphaValue;

    CVec3 cCameraPos, cCameraDirection, cAdjustedDirection;
    CTreeEngine::GetCamera(cCameraPos, cCameraDirection);
    Assign3d(cAdjustedDirection, cCameraDirection);
    float fAzimuth = VecRad2Deg(atan2f(cAdjustedDirection[1], cAdjustedDirection[0]));
    float fPitch = -VecRad2Deg(asinf(cAdjustedDirection[2]));

    if (pTree->m_eLeafLodMethod == CSpeedTreeRT::LOD_SMOOTH)
    {
        pTree->m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, 0, fAzimuth, fPitch, pTree->m_fLeafSizeIncreaseFactor);
        sGeometry.m_sLeaves0.m_bIsActive = (sHighLod != -1 && sHighLod < usLeafLodCount);
        if (sGeometry.m_sLeaves0.m_bIsActive)
        {
            pTree->m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, sHighLod, fAzimuth, fPitch, pTree->m_fLeafSizeIncreaseFactor);
            sGeometry.m_sLeaves0.m_fAlphaTestValue = fHighLodAlphaValue;
        }
        sGeometry.m_sLeaves1.m_bIsActive = (sLowLod != -1 && sLowLod < usLeafLodCount);
        if (sGeometry.m_sLeaves1.m_bIsActive)
        {
            pTree->m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves1, sLowLod, fAzimuth, fPitch, pTree->m_fLeafSizeIncreaseFactor);
            sGeometry.m_sLeaves1.m_fAlphaTestValue = fLowLodAlphaValue;
        }
    }
    else if (pTree->m_eLeafLodMethod == CSpeedTreeRT::LOD_NONE)
    {
        pTree->m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, 0, fAzimuth, fPitch, pTree->m_fLeafSizeIncreaseFactor);
        sGeometry.m_sLeaves0.m_bIsActive = true;
        sGeometry.m_sLeaves0.m_fAlphaTestValue = pTree->m_ucTargetAlphaValue;
        sGeometry.m_sLeaves1.m_bIsActive = false;
    }
    else
    {
        unsigned short usDiscreteLodLevel = pTree->GetDiscreteLeafLodLevel( );
        if (usDiscreteLodLevel < pTree->GetNumLeafLodLevels( ))
        {
            pTree->m_pLeafGeometry->SmallUpdate(sGeometry.m_sLeaves0, usDiscreteLodLevel, fAzimuth, fPitch, pTree->m_fLeafSizeIncreaseFactor);
            sGeometry.m_sLeaves0.m_bIsActive = true;
            sGeometry.m_sLeaves0.m_fAlphaTestValue = pTree->m_ucTargetAlphaValue;
        }
        sGeometry.m_sLeaves1.m_bIsActive = false;
    }
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00788AB0 XB1.2.1 ? PC1.2 0x00929E50 PC1.1 0x009381E0 PC1.0 0x00938070 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078C8F0 XB1.2.1 0x826A1DF8 PC1.2 0x0092E0A0 PC1.1 0x0093CEA0 PC1.0 0x0093CD40 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078D550 XB1.2.1 0x826A2EE0 PC1.2 0x0092ED00 PC1.1 0x0093D980 PC1.0 0x0093D820 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078ADE0 XB1.2.1 0x8269F0E8 PC1.2 0x0092C4E0 PC1.1 0x0093B690 PC1.0 0x0093B530 XB1.0 ?.
