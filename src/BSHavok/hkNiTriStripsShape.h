// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkNiTriStripsShape.h).
#ifndef BSHAVOK_HKNITRISTRIPSSHAPE_H
#define BSHAVOK_HKNITRISTRIPSSHAPE_H

#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include <hkbase/htl/hkArray.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Geometry data whose data flags carry the Havok material in bits 6-11.
// Type location src: FNV PDB.
// CLASS MaterialGeomData. Name src: OR PDB
class MaterialGeomData : public NiGeometryData
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMaterial() { return (m_usDataFlags >> 6) & 0x3F; }
};

// Strips data and collision filter of one part of a bhkNiTriStripsShape cinfo.
// Type location src: FNV PDB.
// CLASS hkNiTriStripsData. Name src: OR PDB
class hkNiTriStripsData
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetMaterial() const { return spGeom ? ((MaterialGeomData*)(NiTriStripsData*)spGeom)->GetMaterial() : 0; }
    NiPointer<NiTriStripsData> spGeom;  // Name src: OR PDB
    UInt32 iFilter;  // Name src: OR PDB
    // FUNCTION PC1.2.1 0x008C6870 XB1.2.1 ? PC1.2 0x0071EB50 PC1.1 0x00797760 PC1.0 0x00797940 XB1.0 ?.
    hkNiTriStripsData(UInt32 filter = 0) : spGeom(0), iFilter(filter) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEmpty() const { bool bEmpty = !spGeom && !iFilter; return bEmpty; }
    // The SDK NiTLargeArray bodies compare parts against 0 (a part built by the closure above):
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator==(const hkNiTriStripsData& rkOther) const
    {
        return spGeom == rkOther.spGeom && iFilter == rkOther.iFilter;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(const hkNiTriStripsData& rkOther) const { return !(*this == rkOther); }
    hkNiTriStripsData& operator=(const hkNiTriStripsData& rkOther);
};

// Out-of-line members of the part array (bhkNiTriStripsShape.cpp).
template <> void NiTLargeArray<hkNiTriStripsData>::SetAt(UInt32 index, const hkNiTriStripsData& element);

// Clears the entries of a part array in place (the array class has no such member in this build).
// Type location src: inferred.
// CLASS bhkNiTriStripsPartArray. Name src: inferred
struct bhkNiTriStripsPartArray : public NiTLargeArray<hkNiTriStripsData>
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008C6BE0 XB1.2.1 0x827DAF60 PC1.2 0x0071EEC0 PC1.1 0x00797AB0 PC1.0 0x00797C90 XB1.0 ?.
    void RemoveAll();
};

// Cinfo of bhkNiTriStripsShape: radius, the strip parts with their filters, and the scale.
// Type location src: FNV PDB.
// CLASS hkNiTriStripsShapeCinfo. Name src: OR PDB
class hkNiTriStripsShapeCinfo : public hkShapeCollectionCinfo  // Name src: OR PDB
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNiTriStripsShapeCinfo() : m_radius(0.0f), pShapesA(0, 1)
    {
        Scale(2) = Scale(1) = Scale(0) = 1.0f;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNiTriStripsData& getAt(UInt32 i) { return pShapesA.m_pBase[i]; }

    float m_radius;                     // 04. Name src: OR PDB
    NiTLargeArray<hkNiTriStripsData> pShapesA; // 08. Name src: OR PDB
    bhkVector4 Scale;                   // 20. Name src: OR PDB
public:
	int getNumSubparts();
};

class hkSerializableCinfo;

// Old bhkMeshShape build block, read raw (0xC0 bytes) by bhkNiTriStripsShape::LoadBinary; twelve Havok arrays.
// Type location src: inferred.
// CLASS hkMeshShapeCinfo. Name src: OR PDB
struct hkMeshShapeCinfo : public hkShapeCollectionCinfo
{
    // ENUM hkMeshShapeCinfo::IndexStridingType. Name src: OR PDB
    // Type location src: inferred.
    enum IndexStridingType { INDICES_INVALID = 0, INDICES_INT16 = 1, INDICES_INT32 = 2, INDICES_MAX_ID = 3 };
    // FUNCTION PC1.2.1 0x008C6DD0 XB1.2.1 0x827DA470 PC1.2 0x0071F0B0 PC1.1 0x00797C80 PC1.0 0x00797E60 XB1.0 ?.
    hkMeshShapeCinfo();
    // Resets the arrays read raw from the stream.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void RebuildFrom()
    {
        m_vertexBaseArray.clearAndDeallocate();
        m_vertexStridingArray.clearAndDeallocate();
        m_numVerticesArray.clearAndDeallocate();
        m_index32BaseArray.clearAndDeallocate();
        m_stridingTypeArray.clearAndDeallocate();
        m_indexStridingArray.clearAndDeallocate();
        m_numTrianglesArray.clearAndDeallocate();
        m_materialIndexBaseArray.clearAndDeallocate();
        m_materialIndexStridingArray.clearAndDeallocate();
        m_materialBaseArray.clearAndDeallocate();
        m_materialStridingArray.clearAndDeallocate();
        m_numMaterialsArray.clearAndDeallocate();
    }
    float m_radius;                     // 04. Name src: OR PDB
    bhkVector4 m_scaling;               // 10. Name src: OR PDB
    int m_numBitsForSubpartIndex;       // 20. Name src: OR PDB
    hkArray<const float*> m_vertexBaseArray; // 24. Name src: OR PDB
    hkArray<int> m_vertexStridingArray; // 30. Name src: OR PDB
    hkArray<int> m_numVerticesArray; // 3C. Name src: OR PDB
    hkArray<const unsigned int*> m_index32BaseArray; // 48. Name src: OR PDB
    hkArray<unsigned char> m_stridingTypeArray; // 54. Name src: OR PDB
    hkArray<int> m_indexStridingArray; // 60. Name src: OR PDB
    hkArray<int> m_numTrianglesArray; // 6C. Name src: OR PDB
    hkArray<const unsigned char*> m_materialIndexBaseArray; // 78. Name src: OR PDB
    hkArray<int> m_materialIndexStridingArray; // 84. Name src: OR PDB
    hkArray<const void*> m_materialBaseArray; // 90. Name src: OR PDB
    hkArray<int> m_materialStridingArray; // 9C. Name src: OR PDB
    hkArray<int> m_numMaterialsArray; // A8. Name src: OR PDB
};

// Shape collection over NiTriStripsData parts; a shape key is (part << 20) | triangle index.
// Type location src: OR PDB.
// CLASS hkNiTriStripsShape. Name src: EXE
class hkNiTriStripsShape : public hkShapeCollection
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkShapeKey getFirstKey() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x009162E0 XB1.2.1 0x8283AA80 PC1.2 0x0076E600 PC1.1 0x00808090 PC1.0 0x00807F60 XB1.0 ?.
    hkNiTriStripsShape(hkNiTriStripsShapeCinfo& arInfo);
    // FUNCTION PC1.2.1 0x00916150 XB1.2.1 ? PC1.2 0x0076E470 PC1.1 0x00807F20 PC1.0 0x00807DF0 XB1.0 ?.
    virtual ~hkNiTriStripsShape();
    // Copies the radius, scale and parts into a cinfo.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00916310 XB1.2.1 0x8283AB10 PC1.2 0x0076E630 PC1.1 0x008080C0 PC1.0 0x00807F90 XB1.0 ?.
    void getCinfo(hkNiTriStripsShapeCinfo& arInfo) const;

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
#ifdef VIBLIVION
        static_cast<hkReferencedObject*>(reinterpret_cast<hkNiTriStripsShape*>(pRaw))->m_memSizeAndFlags = static_cast<hkUint16>(uiSize);
#endif
        return pRaw;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00915FE0 XB1.2.1 0x8283A800 PC1.2 0x0076E300 PC1.1 0x00807DC0 PC1.0 0x00807C90 XB1.0 ?.
    virtual void getAabb(const hkTransform& arLocalToWorld, float afTolerance, hkAabb& arOut) const;
    // Next key whose triangle exists, or -1.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00915C60 XB1.2.1 0x8283A4B0 PC1.2 0x0076DF80 PC1.1 0x00807AA0 PC1.0 0x00807970 XB1.0 ?.
    virtual hkShapeKey getNextKey(hkShapeKey aOldKey) const;
    // Collision filter of the part holding the key.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00915FC0 XB1.2.1 0x8283A7E8 PC1.2 0x0076E2E0 PC1.1 0x00807DA0 PC1.0 0x00807C70 XB1.0 ?.
    virtual unsigned int getCollisionFilterInfo(unsigned int aKey) const;
    // Builds the keyed triangle (scaled to Havok units) with the averaged vertex normal in the buffer.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00915D00 XB1.2.1 0x8283A550 PC1.2 0x0076E020 PC1.1 0x00807B30 PC1.0 0x00807A00 XB1.0 ?.
    virtual const hkShape* getChildShape(hkShapeKey aKey, hkShapeCollection::ShapeBuffer& arBuffer) const;

protected:
    hkVector4 Scale;                  // 10. Name src: OR PDB
    float m_radius;                     // 20. Name src: OR PDB
    NiTLargeArray<hkNiTriStripsData> pShapesA; // 24. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int getNumSubparts() const { return (int)pShapesA.m_uiSize; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 getCollisionFilterAt(int aiIndex) const { return pShapesA.m_pBase[aiIndex].iFilter; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTriStripsData* getGeomDataAt(int aiIndex) const { return pShapesA.m_pBase[aiIndex].spGeom; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNiTriStripsData& getSubpartAt(int aiIndex) { return pShapesA.m_pBase[aiIndex]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkNiTriStripsData& getSubpartAt(int aiIndex) const { return pShapesA.m_pBase[aiIndex]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkNiTriStripsData& getSubPart(UInt32 auiKey) const { return pShapesA.m_pBase[auiKey >> 20]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void addSubpart(const hkNiTriStripsData& arPart) { pShapesA.Add(arPart); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float getRadius() const { return m_radius; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& getScale() { return Scale; }
    UInt32 pad3C;                       // 3C. Name src: inferred
public:
	void setRadius(hkReal);
public:
	void setScale(hkReal);
public:
	void setScale(const hkVector4&);
public:
};

// FUNCTION PC1.2.1 0x008C6DD0 XB1.2.1 0x827DA470 PC1.2 0x0071F0B0 PC1.1 0x00797C80 PC1.0 0x00797E60 XB1.0 ?.
inline hkMeshShapeCinfo::hkMeshShapeCinfo()
{
}

#endif
