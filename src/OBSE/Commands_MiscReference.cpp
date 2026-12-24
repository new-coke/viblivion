#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_MiscReference.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"

#if OBLIVION
#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/Hooks_Script.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/InventoryReference.h"
#include "OBSE/Settings.h"
#include "OBSE/Access.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/TeleportData.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESKey.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/IOManager.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicBallProjectile.h"
#include "Oblivion/Magic/MagicBoltProjectile.h"
#include "Oblivion/Magic/MagicFogProjectile.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "BSShared/BSBound.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"

extern SettingT<GameSettingCollection> fMagicTrackingMultBall;
extern SettingT<GameSettingCollection> fMagicTrackingMultBolt;
extern SettingT<GameSettingCollection> fMagicTrackingMultFog;

// OBSE's TESObjectREFR flag and change bits
enum
{
	kRefFlags_Persistent	= 0x00000400,
	kRefFlags_Disabled		= 0x00000800,
	kRefFlags_Deleted		= 0x00000020,
	kRefFlags_Temporary		= 0x00004000,
	kRefFlags_Taken			= 0x00000022,	// both set when an item is picked up from the world
	kRefFlags_Harvested		= 0x00002000,	// flora

	kRefChanged_Scale			= 0x00000010,
	kRefChanged_DoorExtraTeleport = 0x00100000,
	kRefChanged_Empty			= 0x00010000,
};

enum
{
	kProjectileType_Arrow,
	kProjectileType_Ball,
	kProjectileType_Fog,
	kProjectileType_Bolt,
};

static const UInt32 kFormID_MapMarker = 0x00000010;

static inline bool RefIsDeleted(TESObjectREFR* refr) { return (refr->GetFormFlags() & kRefFlags_Deleted) != 0; }
static inline bool RefIsTaken(TESObjectREFR* refr) { return (refr->GetFormFlags() & kRefFlags_Taken) == kRefFlags_Taken; }
static inline bool RefIsPersistent(TESObjectREFR* refr) { return (refr->GetFormFlags() & kRefFlags_Persistent) != 0; }
static inline TESForm* BaseOf(TESObjectREFR* refr) { return (TESForm*)refr->GetObjectReference(); }

template <class T> static T* GetXData(ExtraDataList* list, UInt8 type) { return static_cast<T*>(list->GetExtraData(type)); }

static bool Cmd_GetTravelHorse_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32* refResult = (UInt32*)&result;
	if (!thisObj) return true;

	ExtraTravelHorse* xHorse = GetXData<ExtraTravelHorse>(thisObj->GetExtra(), EXTRA_TRAVELHORSE);
	if (xHorse)
		*refResult = xHorse->pHorse->GetFormID();
	return true;
}

static bool Cmd_SetTravelHorse_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj) return true;
	TESObjectREFR* objectRef = NULL;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &objectRef))
		return true;
	if (!thisObj || thisObj->GetFormType() != kFormType_ACHR) return true;	//only NPCs may have travel horses

	ExtraTravelHorse* xHorse = GetXData<ExtraTravelHorse>(thisObj->GetExtra(), EXTRA_TRAVELHORSE);
	if (xHorse) {
		*refResult = xHorse->pHorse->GetFormID();
		xHorse->pHorse = objectRef;
	}
	else
	{
		xHorse = new ExtraTravelHorse();
		xHorse->pHorse = objectRef;
		thisObj->GetExtra()->AddExtra(xHorse);
	}

	return true;
}

static bool Cmd_GetOpenKey_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj)	return true;
	REFR_LOCK* lock = thisObj->GetExtra()->GetLock();
	if (lock && lock->pKey)
		*refResult = ((TESForm*)lock->pKey)->GetFormID();

	return true;
}

static bool Cmd_SetOpenKey_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	result = 0;

	if (!thisObj)
		return true;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	if (!form)
		return true;

	TESKey* key = dynamic_cast<TESKey*>(form);
	if (!key)
		return true;

	ExtraLock* xLock = GetXData<ExtraLock>(thisObj->GetExtra(), EXTRA_LOCK);
	if (!xLock)
		xLock = thisObj->GetExtra()->SetLockPtr(new REFR_LOCK);
	else if (!xLock->pLock)
		xLock->pLock = new REFR_LOCK;

	if (xLock)
	{
		xLock->pLock->pKey = key;
		result = 1;
	}

	return true;
}

static TESForm* GetOwner(ExtraDataList* xDataList)
{
	ExtraOwnership* xOwner = GetXData<ExtraOwnership>(xDataList, EXTRA_OWNERSHIP);
	return xOwner ? xOwner->pOwner : NULL;
}

static UInt32 GetOwningFactionRequiredRank(ExtraDataList* xDataList)
{
	ExtraRank* xRank = GetXData<ExtraRank>(xDataList, EXTRA_RANK);
	return xRank ? xRank->iRank : 0;
}

static SInt32 SetOwningFactionRequiredRank(ExtraDataList* xDataList, UInt32 rank)
{
	ExtraRank* xRank = GetXData<ExtraRank>(xDataList, EXTRA_RANK);
	if (xRank)
	{
		UInt32 old_Rank = xRank->iRank;
		xRank->iRank = rank;
		return old_Rank;
	}
	else if (dynamic_cast<TESFaction*>(GetOwner(xDataList)))
		xDataList->AddExtra(new ExtraRank(rank));

	return -1;
}

static bool Cmd_GetParentCellOwner_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj)
		return true;
	if (!thisObj->GetParentCell()) return true;
	TESForm* owner = GetOwner(thisObj->GetParentCell()->GetExtraDataList());
	if (owner)
		*refResult = owner->GetFormID();

	return true;
}

static bool Cmd_GetOwner_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj)
		return true;

	TESForm* owner = GetOwner(thisObj->GetExtra());
	if (owner)
		*refResult = owner->GetFormID();

	return true;
}

static bool Cmd_GetOwningFactionRequiredRank_Execute(COMMAND_ARGS)
{
	result = 0;

	if (!thisObj)
		return true;

	result = GetOwningFactionRequiredRank(thisObj->GetExtra());

	return true;
}

static bool Cmd_GetParentCellOwningFactionRequiredRank_Execute(COMMAND_ARGS)
{
	result = 0;

	if (!thisObj || !thisObj->GetParentCell())
		return true;

	result = GetOwningFactionRequiredRank(thisObj->GetParentCell()->GetExtraDataList());

	return true;
}

static bool Cmd_SetOwningFactionRequiredRank_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 rank = 0;
	if (!thisObj)
		return true;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &rank)) return true;

	result = SetOwningFactionRequiredRank(thisObj->GetExtra(), rank);

	return true;
}

static bool Cmd_SetParentCellOwningFactionRequiredRank_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 rank = 0;
	if (!thisObj)
		return true;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &rank)) return true;
	if (!thisObj->GetParentCell()) return true;

	result = SetOwningFactionRequiredRank(thisObj->GetParentCell()->GetExtraDataList(), rank);

	return true;
}

static SInt8 IsOffLimits(ExtraDataList* xDataList, TESNPC* actor)
{
	SInt8 offLimits = -1;					//return -1 if ownership is ambiguous

	TESForm* owner = GetOwner(xDataList);
	if (owner)
	{
		if (owner->GetFormType() == kFormType_NPC)
		{
			if (owner->GetFormID() == actor->GetFormID())			//owned by this actor
				offLimits = 0;
			else
			{
				ExtraGlobal* global = GetXData<ExtraGlobal>(xDataList, EXTRA_GLOBAL);
				if (global)
					offLimits = global->pGlobal->GetValue() ? 0 : 1;
				else
					offLimits = 1;
			}
		}
		else if (owner->GetFormType() == kFormType_Faction)
		{
			TESFaction* owningFaction = dynamic_cast<TESFaction*>(owner);
			if (owningFaction && !owningFaction->GetEvil())		//no crime to steal from evil factions
			{
				SInt8 reqRank = 0;
				ExtraRank* rank = GetXData<ExtraRank>(xDataList, EXTRA_RANK);
				if (rank)					// ExtraRank only present if required rank > 0
					reqRank = rank->iRank;
				if ((SInt8)static_cast<TESActorBaseData*>(actor)->GetFactionRank(owningFaction, false) >= reqRank)
					offLimits = 0;
				else
					offLimits = 1;
			}
		}
	}
	return offLimits;
}

static bool Cmd_IsOffLimits_Execute(COMMAND_ARGS)
{
	TESNPC* actor = NULL;
	result = 0;

	if (!thisObj)
		return true;
	else if (!ExtractArgs(PASS_EXTRACT_ARGS, &actor))
		return true;

	if (!actor || (TESForm*)actor == (TESForm*)pPlayer->GetObjectReference())	// if actor arg omitted use player
	{
		// let the game do the work if it's the player
		result = thisObj->IsCrimeToActivate() ? 1 : 0;
		return true;
	}

	TESObjectREFR* refObj = thisObj;
	if (refObj->GetParentCell() && !refObj->GetParentCell()->GetInterior() && BaseOf(refObj)->GetFormType() == kFormType_Door)
	{
		// ownership data for doors in exteriors stored on linked door
		DoorTeleportData* tele = thisObj->GetTeleport();
		if (tele)
			refObj = tele->GetLinkedDoor();
	}

	if (!refObj)
		return true;

	SInt8 offLimits = IsOffLimits(refObj->GetExtra(), actor);
	if (offLimits != -1)
		result = offLimits;
	else if (refObj->GetParentCell())
	{
		offLimits = IsOffLimits(refObj->GetParentCell()->GetExtraDataList(), actor);
		if (offLimits == 1)
			result = 1;
	}

	return true;
}

static bool Cmd_IsLoadDoor_Execute(COMMAND_ARGS)
{
	result = 0;

	if (!thisObj)
		return true;

	if (thisObj->GetExtraData(EXTRA_TELEPORT) || thisObj->GetExtraData(EXTRA_TELEPORTMARKER))
		result = 1;

	return true;
}

static bool Cmd_GetLinkedDoor_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj)
		return true;

	DoorTeleportData* tele = thisObj->GetTeleport();
	if (tele && tele->GetLinkedDoor())
		*refResult = tele->GetLinkedDoor()->GetFormID();

	return true;
}

static bool Cmd_GetTeleportCell_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj)
		return true;

	// parentCell will be null if linked door's cell is not currently loaded (e.g. most exterior cells)
	DoorTeleportData* tele = thisObj->GetTeleport();
	if (tele && tele->GetLinkedDoor() && tele->GetLinkedDoor()->GetParentCell())
		*refResult = tele->GetLinkedDoor()->GetParentCell()->GetFormID();

	return true;
}

enum {
	kTeleport_X,
	kTeleport_Y,
	kTeleport_Z,
	kTeleport_Rot,
};

static const float kRadToDegree = 57.29577951f;
static const float kDegreeToRad = 0.01745329252f;

static bool GetTeleportInfo(COMMAND_ARGS, UInt32 which)
{
	result = 0;

	if (!thisObj || BaseOf(thisObj)->GetFormType() != kFormType_Door)
		return true;

	DoorTeleportData* tele = thisObj->GetTeleport();
	if (tele)
	{
		switch (which)
		{
		case kTeleport_X:
			result = tele->GetTeleportPosition().x;
			break;
		case kTeleport_Y:
			result = tele->GetTeleportPosition().y;
			break;
		case kTeleport_Z:
			result = tele->GetTeleportPosition().z;
			break;
		case kTeleport_Rot:
			result = tele->GetTeleportRotation().z * kRadToDegree;
			break;
		}
	}

	return true;
}

static bool Cmd_GetDoorTeleportX_Execute(COMMAND_ARGS)
{
	return GetTeleportInfo(PASS_COMMAND_ARGS, kTeleport_X);
}

static bool Cmd_GetDoorTeleportY_Execute(COMMAND_ARGS)
{
	return GetTeleportInfo(PASS_COMMAND_ARGS, kTeleport_Y);
}

static bool Cmd_GetDoorTeleportZ_Execute(COMMAND_ARGS)
{
	return GetTeleportInfo(PASS_COMMAND_ARGS, kTeleport_Z);
}

static bool Cmd_GetDoorTeleportRot_Execute(COMMAND_ARGS)
{
	return GetTeleportInfo(PASS_COMMAND_ARGS, kTeleport_Rot);
}

static bool Cmd_SetDoorTeleport_Execute(COMMAND_ARGS)
{
	// linkedDoor x y z (rot). if omitted, coords/rot taken from linked ref

	result = 0;
	if (!thisObj || BaseOf(thisObj)->GetFormType() != kFormType_Door)
		return true;

	TESObjectREFR* linkedDoor = NULL;
	float x = 999;
	float y = 999;
	float z = 999;
	float rot = 999;
	UInt32 bTemp = 0;	// script passes 1 to prevent change being saved in savegame

	if (thisObj->GetExtraData(EXTRA_TELEPORTMARKER))
		return true;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &linkedDoor, &x, &y, &z, &rot, &bTemp) && linkedDoor && RefIsPersistent(linkedDoor))	// ###TODO: necessary for linkedref to be door?
	{
		DoorTeleportData* tele = thisObj->GetTeleport();
		if (!tele)
		{
			// OBSE's new ExtraTeleport starts zeroed
			tele = new DoorTeleportData();
			tele->SetTeleportPosition(NiPoint3(0.0f, 0.0f, 0.0f));
			tele->SetTeleportRotation(NiPoint3(0.0f, -0.0f, 0.0f));
			thisObj->GetExtra()->SetTeleportPtr(tele);
		}

		tele->SetLinkedDoor(linkedDoor);
		if (x == 999 && y == 999 && z == 999)
		{
			const NiPoint3& pos = linkedDoor->GetLocationOnReference();
			x = pos.x;
			y = pos.y;
			z = pos.z;
		}

		if (rot == 999)
			rot = linkedDoor->GetAngleOnReference().z;
		else
			rot *= kDegreeToRad;

		tele->SetTeleportPosition(NiPoint3(x, y, z));
		NiPoint3 newRot = tele->GetTeleportRotation();
		newRot.z = rot;
		tele->SetTeleportRotation(newRot);

		// save the changes
		if (!bTemp) {
			thisObj->AddChange(kRefChanged_DoorExtraTeleport);
		}

		result = 1;
	}

	return true;
}

static bool Cmd_LinkToDoor_Execute(COMMAND_ARGS)
{
	TESObjectREFR* door1 = thisObj, * door2 = NULL;

	// avoid very bad things
	if (ExtractArgs(PASS_EXTRACT_ARGS, &door2)
		&& door1 && door2
		&& door1 != door2
		&& RefIsPersistent(door1)
		&& RefIsPersistent(door2)
		&& dynamic_cast<TESObjectDOOR*>(BaseOf(door1))
		&& dynamic_cast<TESObjectDOOR*>(BaseOf(door2))
		)
	{
		// the game ignores CHANGE_DOOR_EXTRA_TELEPORT once a teleport was removed, so only link doors that have none
		if (door1->GetTeleport() || door2->GetTeleport())
			return true;

		TESObjectDOOR::LinkRandomTeleportDoors(door1, door2);

		result = 1.0;
	}

	return true;
}

// ref walking over the cells' reference lists
typedef BSSimpleList<TESObjectREFR*> RefNode;

struct CellScanInfo
{
	RefNode			* prev = NULL;		//last ref returned to script
	TESObjectCELL	* curCell = NULL;	//cell currently being scanned
	TESObjectCELL	* cell = NULL;		//player's current cell
	TESWorldSpace	* world = NULL;
	SInt32	curX;				//offsets of curCell from player's cell
	SInt32	curY;
	UInt8	formType;			//form type to scan for
	UInt8	cellDepth;			//depth of adjacent cells to scan
	bool	includeTakenRefs;
	bool	includeDeletedRefs;

	CellScanInfo()
	{	}

	CellScanInfo(UInt8 _cellDepth, UInt8 _formType, bool _includeTaken, bool _includeDeleted, TESObjectCELL* _cell)
		: prev(NULL), cell(_cell), formType(_formType), cellDepth(_cellDepth), includeTakenRefs(_includeTaken), includeDeletedRefs(_includeDeleted)
	{
		world = cell->GetWorldSpace();

		if (world && cellDepth)		//exterior, cell depth > 0
		{
			curX = cell->GetDataX() - cellDepth;
			curY = cell->GetDataY() - cellDepth;
			curCell = world->GetCellFromCellCoord(curX, curY);
		}
		else
		{
			cellDepth = 0;
			curCell = cell;
			curX = cell->GetDataX();
			curY = cell->GetDataY();
		}
	}

	bool NextCell()		//advance to next cell in area
	{
		if (!world || !cellDepth)
		{
			curCell = NULL;
			return false;
		}

		do
		{
			if (curX - cell->GetDataX() == cellDepth)
			{
				if (curY - cell->GetDataY() == cellDepth)
				{
					curCell = NULL;
					return false;
				}
				else
				{
					curY++;
					curX -= cellDepth * 2;
					curCell = world->GetCellFromCellCoord(curX, curY);
				}
			}
			else
			{
				curX++;
				curCell = world->GetCellFromCellCoord(curX, curY);
			}
		} while (!curCell);

		return true;
	}

	void FirstCell()	//init curCell to point to first valid cell
	{
		if (!curCell)
			NextCell();
	}
};

class RefMatcherDeleted {
public:
	bool Accept(TESObjectREFR* refr) {
		return RefIsDeleted(refr);
	}
};

class RefMatcherAnyForm
{
	bool m_includeTaken;
public:
	RefMatcherAnyForm(bool includeTaken) : m_includeTaken(includeTaken)
		{ }

	bool Accept(TESObjectREFR* refr)
	{
		return m_includeTaken || !RefIsTaken(refr);
	}
};

class RefMatcherFormType
{
	UInt32 m_formType;
	bool m_includeTaken;
	bool m_includedDeleted;
public:
	RefMatcherFormType(UInt32 formType, bool includeTaken, bool includeDeleted) : m_formType(formType), m_includeTaken(includeTaken), m_includedDeleted(includeDeleted)
		{ }

	bool Accept(TESObjectREFR* refr)
	{
		if (!m_includedDeleted && RefIsDeleted(refr))
			return false;
		else if (!m_includeTaken && RefIsTaken(refr))
			return false;
		else if (BaseOf(refr)->GetFormType() == m_formType && BaseOf(refr)->GetFormID() != 7)	//exclude player for kFormType_NPC
			return true;
		else
			return false;
	}
};

class RefMatcherActor
{
	bool m_includedDeleted;
public:
	RefMatcherActor(bool includedDeleted) : m_includedDeleted(includedDeleted)
		{ }

	bool Accept(TESObjectREFR* refr)
	{
		if (!m_includedDeleted && RefIsDeleted(refr))
			return false;
		else if (BaseOf(refr)->GetFormType() == kFormType_Creature)
			return true;
		else if (BaseOf(refr)->GetFormType() == kFormType_NPC && BaseOf(refr)->GetFormID() != 7) //exclude the player
			return true;
		else
			return false;
	}
};

class RefMatcherMapMarker
{
	bool m_includedDeleted;

public:
	RefMatcherMapMarker(bool includedDeleted) : m_includedDeleted(includedDeleted) {}

	bool Accept(TESObjectREFR* refr) {
		return ((m_includedDeleted || !RefIsDeleted(refr)) && BaseOf(refr)->GetFormID() == kFormID_MapMarker);
	}
};

class RefMatcherItem
{
	bool m_includeTaken;
	bool m_includedDeleted;
public:
	RefMatcherItem(bool includeTaken, bool includeDeleted) : m_includeTaken(includeTaken), m_includedDeleted(includeDeleted)
		{ }

	bool Accept(TESObjectREFR* refr)
	{
		if (!m_includedDeleted && RefIsDeleted(refr))
			return false;
		else if (!m_includeTaken && RefIsTaken(refr))
			return false;

		switch (BaseOf(refr)->GetFormType())
		{
			case kFormType_Apparatus:
			case kFormType_Armor:
			case kFormType_Book:
			case kFormType_Clothing:
			case kFormType_Ingredient:
			case kFormType_Misc:
			case kFormType_Weapon:
			case kFormType_Ammo:
			case kFormType_SoulGem:
			case kFormType_Key:
			case kFormType_AlchemyItem:
			case kFormType_SigilStone:
				return true;

			case kFormType_Light:
			{
				TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(BaseOf(refr));
				if (light && light->GetCanCarry())
					return true;
			}
			default:
				break;
		}
		return false;
	}
};

class ProjectileFinder
{
	Actor		* m_owningActor = NULL;
	MagicCaster	* m_magicCaster = NULL;
	TESForm		* m_form = NULL;
	MagicItem	* m_magicItem = NULL;
	UInt32		m_type;
public:
	float curLifetime;

	enum {
		kType_Any,
		kType_Arrow,
		kType_Magic
	};

	ProjectileFinder(UInt32 type, Actor* actor, TESForm* formToMatch)
		: m_owningActor(actor), m_form(formToMatch), m_magicItem(NULL), m_type(type), curLifetime(0)
	{
		// OBSE cast m_magicItem itself here, so the spell filter never applied
		m_magicCaster = m_owningActor ? static_cast<MagicCaster*>(m_owningActor) : NULL;
	}

	bool Accept(TESObjectREFR* refr)
	{
		if (BaseOf(refr)->GetFormType() != kFormType_Ammo || RefIsDeleted(refr))
			return false;

		MagicProjectile* magic = dynamic_cast<MagicProjectile*>(refr);
		ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(refr);

		switch (m_type)
		{
		case kType_Arrow:
			if (m_form && BaseOf(refr) != m_form)
				return false;

			if (!arrow)
				return false;
			else if (PRIV(arrow, ArrowProjectile_pShooter) != m_owningActor)
				return false;
			else
			{
				curLifetime = PRIV(arrow, ArrowProjectile_fAge);
				return true;
			}

		case kType_Magic:
			if (!magic)
				return false;
			else if (magic->GetCaster() != m_magicCaster)
				return false;
			else if (m_magicItem && magic->GetSpell() != m_magicItem)
				return false;
			else
			{
				curLifetime = magic->GetAge();
				return true;
			}
		case kType_Any:
			if (!m_owningActor)
				return true;

			if (arrow && PRIV(arrow, ArrowProjectile_pShooter) == m_owningActor)
			{
				curLifetime = PRIV(arrow, ArrowProjectile_fAge);
				return true;
			}

			if (magic && magic->GetCaster() == m_magicCaster)
			{
				curLifetime = magic->GetAge();
				return true;
			}

			return false;
		default:		// uh-oh
			return false;
		}
	}
};

// first accepted node after prev (or from the head), skipping empty nodes
template <class Op>
static RefNode* FindRef(RefNode* head, Op&& op, RefNode* prev)
{
	RefNode* cur = prev ? prev->m_pkNext : head;
	while (cur && !(cur->m_item && op.Accept(cur->m_item)))
		cur = cur->m_pkNext;
	return cur;
}

template <class Op>
static UInt32 CountRefs(RefNode* head, Op&& op)
{
	UInt32 count = 0;
	for (RefNode* cur = head; cur; cur = cur->m_pkNext)
		if (cur->m_item && op.Accept(cur->m_item))
			count++;
	return count;
}

static RefNode* GetCellRefEntry(RefNode* head, UInt32 formType, RefNode* prev, bool includeTaken, bool includeDeleted, ProjectileFinder* projFinder = NULL)
{
	RefNode* entry = NULL;
	switch (formType)
	{
	case 0:		//Any type
		entry = FindRef(head, RefMatcherAnyForm(includeTaken), prev);
		break;
	case 69:	//Actor
		entry = FindRef(head, RefMatcherActor(includeDeleted), prev);
		break;
	case 70:	//Inventory Item
		entry = FindRef(head, RefMatcherItem(includeTaken, includeDeleted), prev);
		break;
	case 71:	//Owned Projectile
		if (projFinder)
			entry = FindRef(head, *projFinder, prev);
		break;
	case 72:	// map marker
		entry = FindRef(head, RefMatcherMapMarker(includeDeleted), prev);
		break;
	case 90:
		entry = FindRef(head, RefMatcherDeleted(), prev);
		break;
	default:
		entry = FindRef(head, RefMatcherFormType(formType, includeTaken, includeDeleted), prev);
	}

	return entry;
}

// scan state per script
static std::map<UInt32, CellScanInfo> s_scanScripts;

static TESObjectREFR* CellScan(Script* scriptObj, TESObjectCELL* cellToScan = NULL, UInt32 formType = 0, UInt32 cellDepth = 0, bool getFirst = false, bool includeTaken = false, bool includeDeleted = false, ProjectileFinder* projFinder = NULL)
{
	UInt32 idx = scriptObj->GetFormID();

	if (getFirst)
		s_scanScripts.erase(idx);
	bool isScriptUnRegistered = s_scanScripts.find(idx) == s_scanScripts.end();
	if (isScriptUnRegistered && cellToScan)
	{
		s_scanScripts[idx] = CellScanInfo(cellDepth, formType, includeTaken, includeDeleted, cellToScan);
		s_scanScripts[idx].FirstCell();
	}
	else if (isScriptUnRegistered && cellToScan == nullptr) {
		Console_Print("[ERROR], attempted to call GetNextRef after a Null reference, without reinit the cell scan with GetFirstRef. In Script %08X", scriptObj->GetFormID());
		return nullptr;
	}

	CellScanInfo* info = &(s_scanScripts[idx]);

	bool bContinue = true;
	while (bContinue)
	{
		info->prev = info->curCell ? GetCellRefEntry(info->curCell->GetRefList(), info->formType, info->prev, info->includeTakenRefs, info->includeDeletedRefs, projFinder) : NULL;
		if (!info->prev || !info->prev->m_item)				//no ref found
		{
			if (!info->NextCell())			//check next cell if possible
				bContinue = false;
		}
		else if (!pModelLoader->IsReferenceQueued(info->prev->m_item))	// don't include newly-queued refs
			bContinue = false;			//found a ref
	}

	if (info->prev)
		return info->prev->m_item;
	else
	{
		s_scanScripts.erase(idx);
		return NULL;
	}
}

static bool GetFirstRef_Execute(COMMAND_ARGS, bool bUsePlayerCell = true)
{
	UInt32 formType = 0;
	UInt32 cellDepth = -1;
	UInt32 bIncludeTakenRefs = 0;
	UInt32 bIncludeDeletedRefs = 0;
	UInt32* refResult = (UInt32*)&result;
	TESObjectCELL* cell = NULL;
	*refResult = 0;

	PlayerCharacter* pc = pPlayer;
	if (!pc)
		return true;						//avoid crash when these functions called in main menu before parentCell instantiated

	if (bUsePlayerCell)
	{
		if (ExtractArgs(PASS_EXTRACT_ARGS, &formType, &cellDepth, &bIncludeTakenRefs, &bIncludeDeletedRefs))
			cell = pc->GetParentCell();
		else
			return true;
	}
	else
		if (!ExtractArgs(PASS_EXTRACT_ARGS, &cell, &formType, &cellDepth, &bIncludeTakenRefs, &bIncludeDeletedRefs))
			return true;

	if (!cell)
		return true;

	if (cellDepth == -1)
		cellDepth = 0;

	TESObjectREFR* refr = CellScan(scriptObj, cell, formType, cellDepth, true, bIncludeTakenRefs ? true : false, bIncludeDeletedRefs ? true : false);
	if (refr)
		*refResult = refr->GetFormID();

	if (IsConsoleMode())
		Console_Print("GetFirstRef >> %08x", *refResult);

	return true;
}

static bool Cmd_GetFirstRef_Execute(COMMAND_ARGS)
{
	GetFirstRef_Execute(PASS_COMMAND_ARGS, true);
	return true;
}

static bool Cmd_GetFirstRefInCell_Execute(COMMAND_ARGS)
{
	GetFirstRef_Execute(PASS_COMMAND_ARGS, false);
	return true;
}

static bool Cmd_GetNextRef_Execute(COMMAND_ARGS)
{
	PlayerCharacter* pc = pPlayer;
	if (!pc || !(pc->GetParentCell()))
		return true;						//avoid crash when these functions called in main menu before parentCell instantiated

	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	TESObjectREFR* refr = CellScan(scriptObj);
	if (refr)
		*refResult = refr->GetFormID();

	return true;
}

static bool GetNumRefs_Execute(COMMAND_ARGS, bool bUsePlayerCell = true)
{
	result = 0;
	UInt32 formType = 0;
	UInt32 cellDepth = -1;
	UInt32 includeTakenRefs = 0;
	UInt32 includeDeletedRefs = 0;

	PlayerCharacter* pc = pPlayer;
	if (!pc || !(pc->GetParentCell()))
		return true;						//avoid crash when these functions called in main menu before parentCell instantiated

	TESObjectCELL* cell = NULL;
	if (bUsePlayerCell)
	{
		if (ExtractArgs(PASS_EXTRACT_ARGS, &formType, &cellDepth, &includeTakenRefs, &includeDeletedRefs))
			cell = pc->GetParentCell();
		else
			return true;
	}
	else if (!ExtractArgs(PASS_EXTRACT_ARGS, &cell, &formType, &cellDepth, &includeTakenRefs, &includeDeletedRefs))
		return true;

	if (!cell)
		return true;

	bool bIncludeTakenRefs = includeTakenRefs ? true : false;
	bool bIncludeDeltedRefs = includeDeletedRefs ? true : false;
	if (cellDepth == -1)
		cellDepth = 0;

	CellScanInfo info(cellDepth, formType, bIncludeTakenRefs, bIncludeDeltedRefs, cell);
	info.FirstCell();

	while (info.curCell)
	{
		RefNode* head = info.curCell->GetRefList();
		switch (formType)
		{
		case 0:
			result += CountRefs(head, RefMatcherAnyForm(bIncludeTakenRefs));
			break;
		case 69:
			result += CountRefs(head, RefMatcherActor(bIncludeDeltedRefs));
			break;
		case 70:
			result += CountRefs(head, RefMatcherItem(bIncludeTakenRefs, bIncludeDeltedRefs));
			break;
		case 72:
			result += CountRefs(head, RefMatcherMapMarker(bIncludeDeltedRefs));
			break;
		case 90:
			result += CountRefs(head, RefMatcherDeleted());
			break;
		default:
			result += CountRefs(head, RefMatcherFormType(formType, bIncludeTakenRefs, bIncludeDeltedRefs));
		}
		info.NextCell();
	}

	return true;
}

static bool Cmd_GetNumRefs_Execute(COMMAND_ARGS)
{
	GetNumRefs_Execute(PASS_COMMAND_ARGS, true);
	return true;
}

static bool Cmd_GetNumRefsInCell_Execute(COMMAND_ARGS)
{
	GetNumRefs_Execute(PASS_COMMAND_ARGS, false);
	return true;
}

static bool Cmd_IsPersistent_Execute(COMMAND_ARGS)
{
	result = 0;

	if (thisObj)
		result = RefIsPersistent(thisObj) ? 1 : 0;

	return true;
}

//SetPersistent not exposed because changes are not saved
static bool Cmd_SetPersistent_Execute(COMMAND_ARGS)
{
	UInt32 persistent = 0;
	result = 0;

	ExtractArgs(PASS_EXTRACT_ARGS, &persistent);
	if (thisObj)
	{
		if (persistent)
			thisObj->SetFormFlags(thisObj->GetFormFlags() | kRefFlags_Persistent);
		else
			thisObj->SetFormFlags(thisObj->GetFormFlags() & ~kRefFlags_Persistent);
	}

	return true;
}

static bool Cmd_GetNumChildRefs_Execute(COMMAND_ARGS)
{
	result = 0;

	if (!thisObj)
		return true;

	BSSimpleList<TESObjectREFR*>* kids = thisObj->GetEnableStateChildList();
	UInt32 count = 0;
	for (; kids && kids->m_item; kids = kids->m_pkNext)
		count++;
	result = count;

	return true;
}

static bool Cmd_GetNthChildRef_Execute(COMMAND_ARGS)
{
	UInt32 idx = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &idx))
		return true;
	else if (!thisObj)
		return true;

	BSSimpleList<TESObjectREFR*>* kids = thisObj->GetEnableStateChildList();
	UInt32 count = 0;
	while (kids && count < idx && kids->m_item)
	{
		++count;
		kids = kids->m_pkNext;
	}
	if (count == idx && kids && kids->m_item)
		*refResult = kids->m_item->GetFormID();

	return true;
}

static bool Cmd_SetScaleEX_Execute(COMMAND_ARGS)
{
	float newScale = 0;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &newScale))
		return true;
	else if (!thisObj)
		return true;

	PRIV(thisObj, TESObjectREFR_fRefScale) = newScale;
	thisObj->AddChange(kRefChanged_Scale);
	result = 1;

	return true;
}

static bool Cmd_IsActivatable_Execute(COMMAND_ARGS)
{
	result = 0;

	if (!thisObj)
		return true;

	UInt32 type = BaseOf(thisObj)->GetFormType();
	if (type >= kFormType_Activator && type <= kFormType_Ingredient)
		result = 1;
	else if (type == kFormType_Light)
		result = 1;
	else if (type == kFormType_Misc)
		result = 1;
	else if (type >= kFormType_Flora && type <= kFormType_Creature)
		result = 1;
	else if (type >= kFormType_SoulGem && type <= kFormType_AlchemyItem)
		result = 1;
	else if (type == kFormType_SigilStone)
		result = 1;

	return true;
}

static bool Cmd_IsHarvested_Execute(COMMAND_ARGS)
{
	result = 0;
	if (!thisObj)
		return true;
	else if (BaseOf(thisObj)->GetFormType() != kFormType_Flora)
		return true;

	if (thisObj->GetFormFlags() & kRefFlags_Harvested)
		result = 1;

	return true;
}

static bool Cmd_SetHarvested_Execute(COMMAND_ARGS)
{
	UInt32 bHarvested = 0;
	if (!thisObj || BaseOf(thisObj)->GetFormType() != kFormType_Flora)
		return true;
	else if (!ExtractArgs(PASS_EXTRACT_ARGS, &bHarvested))
		return true;

	if (bHarvested) {
		thisObj->SetFormFlags(thisObj->GetFormFlags() | kRefFlags_Harvested);
		thisObj->AddChange(kRefChanged_Empty);
	}
	else {
		thisObj->SetFormFlags(thisObj->GetFormFlags() & ~kRefFlags_Harvested);
		thisObj->RemoveChange(kRefChanged_Empty);
	}
	return true;
}

static bool Cmd_HasBeenPickedUp_Execute(COMMAND_ARGS)
{
	result = 0;
	if (thisObj && RefIsTaken(thisObj))
		result = 1;

	return true;
}

static bool Cmd_SetHasBeenPickedUp_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 bPickedUp = 0;

	if (!thisObj)
		return true;
	else if (!ExtractArgs(PASS_EXTRACT_ARGS, &bPickedUp))
		return true;

	if (bPickedUp)
		thisObj->SetFormFlags(thisObj->GetFormFlags() | kRefFlags_Taken);
	else
		thisObj->SetFormFlags(thisObj->GetFormFlags() & ~kRefFlags_Taken);
	return true;
}

static UInt32 GetProjectileType(TESObjectREFR* mob)
{
	if (mob && BaseOf(mob)->GetFormType() == kFormType_Ammo)
	{
		if (dynamic_cast<ArrowProjectile*>(mob))
			return kProjectileType_Arrow;
		if (dynamic_cast<MagicBallProjectile*>(mob))
			return kProjectileType_Ball;
		if (dynamic_cast<MagicBoltProjectile*>(mob))
			return kProjectileType_Bolt;
		if (dynamic_cast<MagicFogProjectile*>(mob))
			return kProjectileType_Fog;
	}

	return -1;
}

static bool Cmd_GetProjectileType_Execute(COMMAND_ARGS)
{
	result = -1;

	if (thisObj)
		result = (SInt32)GetProjectileType(thisObj);

	return true;
}

static bool Cmd_GetMagicProjectileSpell_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj)
	{
		MagicProjectile* mag = dynamic_cast<MagicProjectile*>(thisObj);
		if (mag && mag->GetSpell())
		{
			SpellItem* spell = dynamic_cast<SpellItem*>(mag->GetSpell());
			if (spell)
				*refResult = spell->GetFormID();
			else	//try as enchantment
			{
				EnchantmentItem* enchItem = dynamic_cast<EnchantmentItem*>(mag->GetSpell());
				if (enchItem)
					*refResult = enchItem->GetFormID();
			}
		}
	}

	return true;
}

static bool Cmd_GetArrowProjectileEnchantment_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj)
	{
		ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(thisObj);
		if (arrow && PRIV(arrow, ArrowProjectile_pEnchantment))
			*refResult = ((TESForm*)PRIV(arrow, ArrowProjectile_pEnchantment))->GetFormID();
	}

	return true;
}

static bool Cmd_GetArrowProjectileBowEnchantment_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj)
	{
		ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(thisObj);
		if (arrow && PRIV(arrow, ArrowProjectile_pBowEnchantment))
			*refResult = ((TESForm*)PRIV(arrow, ArrowProjectile_pBowEnchantment))->GetFormID();
	}

	return true;
}

static bool Cmd_GetArrowProjectilePoison_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj)
	{
		ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(thisObj);
		if (arrow && PRIV(arrow, ArrowProjectile_pPoison))
			*refResult = ((TESForm*)PRIV(arrow, ArrowProjectile_pPoison))->GetFormID();
	}

	return true;
}

static bool Cmd_GetProjectileSource_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj)
	{
		MagicProjectile* mag = dynamic_cast<MagicProjectile*>(thisObj);
		if (mag)
		{
			if (mag->GetCaster())
			{
				Actor* caster = dynamic_cast<Actor*>(mag->GetCaster());
				if (caster)
					*refResult = caster->GetFormID();
				else
				{
					NonActorMagicCaster* nonActor = dynamic_cast<NonActorMagicCaster*>(mag->GetCaster());
					if (nonActor && PRIV(nonActor, NonActorMagicCaster_pCasterObject))
						*refResult = PRIV(nonActor, NonActorMagicCaster_pCasterObject)->GetFormID();
				}
			}
		}
		else
		{
			ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(thisObj);
			if (arrow && PRIV(arrow, ArrowProjectile_pShooter))
				*refResult = PRIV(arrow, ArrowProjectile_pShooter)->GetFormID();
		}
	}

	return true;
}

static void ReduceMagicProjectileCounterFor(MagicProjectile* proj) {
	if (dynamic_cast<MagicBallProjectile*>(proj))
		MagicProjectile::RemoveTrackedProjectile(fMagicTrackingMultBall.uValue.f);
	else if (dynamic_cast<MagicBoltProjectile*>(proj))
		MagicProjectile::RemoveTrackedProjectile(fMagicTrackingMultBolt.uValue.f);
	else if (dynamic_cast<MagicFogProjectile*>(proj))
		MagicProjectile::RemoveTrackedProjectile(fMagicTrackingMultFog.uValue.f);
	else
		_MESSAGE("[ERROR] Unknow projectile type");
}

static bool Cmd_SetMagicProjectileSpell_Execute(COMMAND_ARGS)
{
	if (!thisObj)
		return true;

	SpellItem* spell = NULL;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &spell))
		return true;

	MagicProjectile* mag = dynamic_cast<MagicProjectile*>(thisObj);
	if (mag && spell)
		PRIV(mag, MagicProjectile_pSpell) = static_cast<MagicItem*>(spell);

	return true;
}

static bool Cmd_SetPlayerProjectile_Execute(COMMAND_ARGS)
{
	if (!thisObj)
		return true;

	MagicProjectile* mag = dynamic_cast<MagicProjectile*>(thisObj);
	if (mag)
	{
		MagicCaster* caster = pPlayer ? static_cast<MagicCaster*>(pPlayer) : NULL;
		if (caster && mag->GetCaster() != caster) {
			mag->SetCaster(caster);
			ReduceMagicProjectileCounterFor(mag);
		}
	}
	else
	{
		ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(thisObj);
		if (arrow)
			PRIV(arrow, ArrowProjectile_pShooter) = pPlayer;
	}

	return true;
}

//NULL for projectile source = BAD.
static bool Cmd_ClearProjectileSource_Execute(COMMAND_ARGS)
{
	return true;
}

static bool Cmd_GetRefCount_Execute(COMMAND_ARGS)
{
	result = 1;
	if (!thisObj)
		return true;

	ExtraCount* xCount = GetXData<ExtraCount>(thisObj->GetExtra(), EXTRA_COUNT);
	if (xCount)
		result = xCount->iCount;
	return true;
}

static bool Cmd_SetRefCount_Execute(COMMAND_ARGS)
{
	if (thisObj) {
		InventoryReference* iref = InventoryReference::GetForRefID(thisObj->GetFormID());
		if (iref && iref->GetContainer()) {
			_WARNING("SetRefCount cannot be called on an inventory reference");
			return true;
		}
	}

	UInt32 newCount = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &newCount))
		return true;
	else if (!thisObj || newCount > 32767 || newCount < 1)
		return true;

	ExtraCount* xCount = GetXData<ExtraCount>(thisObj->GetExtra(), EXTRA_COUNT);
	if (xCount)
		xCount->iCount = newCount;
	else
		thisObj->GetExtra()->AddExtra(new ExtraCount(newCount));

	return true;
}

// open, close, loop
static TESSound** GetSoundSlot(TESForm* form, UInt32 whichSound)
{
	switch (form->GetFormType())
	{
	case kFormType_Door:
		{
			TESObjectDOOR* door = dynamic_cast<TESObjectDOOR*>(form);
			return door ? &OBSEAccess::TESObjectDOOR_Sound(door, whichSound) : NULL;
		}
	case kFormType_Container:
		{
			if (whichSound == 2)
				return NULL;
			TESObjectCONT* cont = dynamic_cast<TESObjectCONT*>(form);
			return cont ? &OBSEAccess::TESObjectCONT_Sound(cont, whichSound) : NULL;
		}
	case kFormType_Activator:
		{
			if (whichSound != 2)
				return NULL;
			TESObjectACTI* acti = dynamic_cast<TESObjectACTI*>(form);
			return acti ? &PRIV(acti, TESObjectACTI_pSoundLoop) : NULL;
		}
	case kFormType_Light:
		{
			if (whichSound != 2)
				return NULL;
			TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(form);
			return light ? &PRIV(light, TESObjectLIGH_m_pSound) : NULL;
		}
	default:
		return NULL;
	}
}

static bool GetSound_Execute(COMMAND_ARGS, UInt32 whichSound)
{
	TESForm* form = NULL;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (whichSound > 2)
		return false;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
		return false;

	form = TryGetREFRParent(form);
	if (!form)
	{
		if (thisObj)
			form = BaseOf(thisObj);
		else
			return false;
	}

	TESSound** slot = GetSoundSlot(form, whichSound);
	if (!slot)
		return false;
	if (*slot)
		*refResult = ((TESForm*)*slot)->GetFormID();

	return true;
}

static bool Cmd_GetOpenSound_Execute(COMMAND_ARGS)
{
	result = 0;
	GetSound_Execute(PASS_COMMAND_ARGS, 0);
	return true;
}

static bool Cmd_GetCloseSound_Execute(COMMAND_ARGS)
{
	result = 0;
	GetSound_Execute(PASS_COMMAND_ARGS, 1);
	return true;
}

static bool Cmd_GetLoopSound_Execute(COMMAND_ARGS)
{
	result = 0;
	GetSound_Execute(PASS_COMMAND_ARGS, 2);
	return true;
}

static bool SetSound_Execute(COMMAND_ARGS, UInt32 whichSound)
{
	TESForm* form = NULL;
	TESSound* sound = NULL;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (whichSound > 2)
		return false;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &sound, &form))
		return false;

	form = TryGetREFRParent(form);
	if (!form)
	{
		if (thisObj)
			form = BaseOf(thisObj);
		else
			return false;
	}

	TESSound** slot = GetSoundSlot(form, whichSound);
	if (!slot)
		return false;
	*slot = sound;

	return true;
}

static bool Cmd_SetOpenSound_Execute(COMMAND_ARGS)
{
	result = 0;
	SetSound_Execute(PASS_COMMAND_ARGS, 0);
	return true;
}

static bool Cmd_SetCloseSound_Execute(COMMAND_ARGS)
{
	result = 0;
	SetSound_Execute(PASS_COMMAND_ARGS, 1);
	return true;
}

static bool Cmd_SetLoopSound_Execute(COMMAND_ARGS)
{
	result = 0;
	SetSound_Execute(PASS_COMMAND_ARGS, 2);
	return true;
}

// refIDs flagged for deletion by DeleteReference; IDs rather than pointers in case a form is unloaded
static std::set<UInt32> s_deletedREFRs;

static void QueueRefForDeletion(TESObjectREFR* refr)
{
	if (refr->GetFormFlags() & kRefFlags_Temporary)	// don't axe a temporary object, though it should never reach this point anyway.
		return;

	s_deletedREFRs.insert(refr->GetFormID());
}

void DoDeferredDelete()
{
	if (!pIOManager || !pModelLoader)
		return;

	for (auto iter = s_deletedREFRs.begin(); iter != s_deletedREFRs.end(); )
	{
		TESObjectREFR* refr = dynamic_cast<TESObjectREFR*>(LookupFormByID(*iter));
		if (refr)
		{
			if (!pModelLoader->IsReferenceQueued(refr))		// only delete if no tasks are queued for reference
			{
				if (FreeRef)
					delete refr;
				else
					refr->~TESObjectREFR();
				s_deletedREFRs.erase(iter++);
			}
			else
				++iter;
		}
		else			// refForm not found, remove from set
			s_deletedREFRs.erase(iter++);
	}
}

// <Modified from original>
static bool Cmd_DeleteReference_Execute(COMMAND_ARGS)
{
	result = 0;

	// Don't delete temp refs or non-dynamic refs
	if (thisObj && thisObj->IsCloned() && !(thisObj->GetFormFlags() & kRefFlags_Temporary))
	{
		// don't delete objects in inventories
		// references must be disabled before deletion
		if (!contObj && (thisObj->GetFormFlags() & kRefFlags_Disabled))
		{
			if (pIOManager)
			{
				QueueRefForDeletion(thisObj);
				result = 1;
			}
		}
	}

	return true;
}

enum ProjectileDataType {
	kProjectile_Speed,
	kProjectile_Distance,
	kProjectile_Time,
	kProjectile_Source
};

static bool GetProjectileValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	if (!thisObj)
		return true;

	MagicProjectile* mag = dynamic_cast<MagicProjectile*>(thisObj);
	if (mag)
	{
		switch (whichValue)
		{
		case kProjectile_Speed:
			result = PRIV(mag, MagicProjectile_fSpeed);
			return true;
		case kProjectile_Distance:
			result = PRIV(mag, MagicProjectile_fDistanceMoved);
			return true;
		case kProjectile_Time:
			result = mag->GetAge();
			return true;
		default:
			return true;
		}
	}
	else
	{
		ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(thisObj);
		if (arrow)
		{
			switch (whichValue)
			{
			case kProjectile_Speed:
				result = PRIV(arrow, ArrowProjectile_fSpeed);
				return true;
			case kProjectile_Time:
				result = PRIV(arrow, ArrowProjectile_fAge);
				return true;
			case kProjectile_Distance:
				// OBSE never exposed this for arrows
				return true;
			default:
				return true;
			}
		}
	}

	return true;
}

static bool Cmd_GetProjectileSpeed_Execute(COMMAND_ARGS)
{
	return GetProjectileValue_Execute(PASS_COMMAND_ARGS, kProjectile_Speed);
}

static bool Cmd_GetProjectileDistanceTraveled_Execute(COMMAND_ARGS)
{
	return GetProjectileValue_Execute(PASS_COMMAND_ARGS, kProjectile_Distance);
}

static bool Cmd_GetProjectileLifetime_Execute(COMMAND_ARGS)
{
	return GetProjectileValue_Execute(PASS_COMMAND_ARGS, kProjectile_Time);
}

enum ArrowAdditionType {
	kArrow_BowEnchantment,
	kArrow_Enchantment,
	kArrow_Poison
};

static bool SetArrowProjectileValue(COMMAND_ARGS, UInt32 whichValue)
{
	EnchantmentItem* enchItem = NULL;
	AlchemyItem* alchItem = NULL;
	TESForm* formArg = NULL;
	result = 0;

	if (!thisObj)
		return true;

	ArrowProjectile* arrow = dynamic_cast<ArrowProjectile*>(thisObj);
	if (arrow)
	{
		bool bExtracted = ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &formArg);
		if (whichValue < kArrow_Poison)
			enchItem = dynamic_cast<EnchantmentItem*>(formArg);
		else
			alchItem = dynamic_cast<AlchemyItem*>(formArg);

		if (bExtracted)
		{
			switch (whichValue)
			{
			case kArrow_Poison:
				PRIV(arrow, ArrowProjectile_pPoison) = alchItem;
				break;
			case kArrow_Enchantment:
				PRIV(arrow, ArrowProjectile_pEnchantment) = enchItem;
				break;
			case kArrow_BowEnchantment:
				PRIV(arrow, ArrowProjectile_pBowEnchantment) = enchItem;
				break;
			}
		}
	}

	return true;
}

static bool Cmd_SetArrowProjectileEnchantment_Execute(COMMAND_ARGS)
{
	return SetArrowProjectileValue(PASS_COMMAND_ARGS, kArrow_Enchantment);
}

static bool Cmd_SetArrowProjectileBowEnchantment_Execute(COMMAND_ARGS)
{
	return SetArrowProjectileValue(PASS_COMMAND_ARGS, kArrow_BowEnchantment);
}

static bool Cmd_SetArrowProjectilePoison_Execute(COMMAND_ARGS)
{
	return SetArrowProjectileValue(PASS_COMMAND_ARGS, kArrow_Poison);
}

static bool SetProjectileValue(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	if (!thisObj)
		return true;

	Actor* actor = NULL;
	float newValue = 0;

	ArrowProjectile* arrow = NULL;
	MagicProjectile* data = NULL;
	UInt32 projType = GetProjectileType(thisObj);
	if (projType == kProjectileType_Arrow)
	{
		arrow = dynamic_cast<ArrowProjectile*>(thisObj);
		if (!arrow)
			return true;
	}
	else if (projType != -1)
	{
		data = dynamic_cast<MagicProjectile*>(thisObj);
		if (!data)
			return true;
	}
	else
		return true;	// OBSE dereferenced NULL here

	switch (whichValue)
	{
	case kProjectile_Speed:
		if (ExtractArgs(PASS_EXTRACT_ARGS, &newValue))
		{
			if (projType == kProjectileType_Arrow)
				PRIV(arrow, ArrowProjectile_fSpeed) = newValue;
			else
				PRIV(data, MagicProjectile_fSpeed) = newValue;
		}
		break;
	case kProjectile_Source:
		if (ExtractArgs(PASS_EXTRACT_ARGS, &actor))
		{
			if (projType == kProjectileType_Arrow)
				PRIV(arrow, ArrowProjectile_pShooter) = actor;
			else {
				MagicCaster* newCaster = actor ? static_cast<MagicCaster*>(actor) : NULL;
				if (data->GetCaster() != newCaster) {
					data->SetCaster(newCaster);
					if (pPlayer && newCaster == static_cast<MagicCaster*>(pPlayer)) ReduceMagicProjectileCounterFor(data);
				}
			}
		}
		break;
	}

	return true;
}

static bool Cmd_SetProjectileSource_Execute(COMMAND_ARGS)
{
	return SetProjectileValue(PASS_COMMAND_ARGS, kProjectile_Source);
}

static bool Cmd_SetProjectileSpeed_Execute(COMMAND_ARGS)
{
	return SetProjectileValue(PASS_COMMAND_ARGS, kProjectile_Speed);
}

enum MapMarkerType {
	kMapMarker_Visible,
	kMapMarker_CanTravel,
	kMapMarker_Type
};

enum MapMarkerMode {
	kSet,
	kGet
};

static bool MapMarkerCommand_Execute(COMMAND_ARGS, UInt32 mode, UInt32 attribute)
{
	UInt32 intArg = 0;
	result = 0;

	if (!thisObj)
		return true;
	else if (mode == kSet && !ExtractArgs(PASS_EXTRACT_ARGS, &intArg))
		return true;

	// OBSE never marked the ref changed here
	MapMarkerData* data = thisObj->GetExtra()->GetMapMarkerData();
	if (data)
	{
		switch (mode)
		{
		case kSet:
			switch (attribute)
			{
			case kMapMarker_Visible:
				data->SetVisible(intArg ? true : false);
				break;
			case kMapMarker_CanTravel:
				data->SetTravelLoc(intArg ? true : false);
				break;
			case kMapMarker_Type:
				PRIV(data, MapMarkerData_sType) = intArg;
				break;
			default:
				return true;
			}

			break;
		case kGet:
			switch (attribute)
			{
			case kMapMarker_Visible:
				result = data->GetVisible() ? 1 : 0;
				break;
			case kMapMarker_CanTravel:
				result = data->GetTravelLoc() ? 1 : 0;
				break;
			case kMapMarker_Type:
				result = PRIV(data, MapMarkerData_sType);
				break;
			}
		}
	}

	return true;
}

static bool Cmd_IsMapMarkerVisible_Execute(COMMAND_ARGS)
{
	return MapMarkerCommand_Execute(PASS_COMMAND_ARGS, kGet, kMapMarker_Visible);
}

static bool Cmd_SetMapMarkerVisible_Execute(COMMAND_ARGS)
{
	return MapMarkerCommand_Execute(PASS_COMMAND_ARGS, kSet, kMapMarker_Visible);
}

static bool Cmd_CanTravelToMapMarker_Execute(COMMAND_ARGS)
{
	return MapMarkerCommand_Execute(PASS_COMMAND_ARGS, kGet, kMapMarker_CanTravel);
}

static bool Cmd_SetCanTravelToMapMarker_Execute(COMMAND_ARGS)
{
	return MapMarkerCommand_Execute(PASS_COMMAND_ARGS, kSet, kMapMarker_CanTravel);
}

static bool Cmd_GetMapMarkerType_Execute(COMMAND_ARGS)
{
	return MapMarkerCommand_Execute(PASS_COMMAND_ARGS, kGet, kMapMarker_Type);
}

static bool Cmd_SetMapMarkerType_Execute(COMMAND_ARGS)
{
	return MapMarkerCommand_Execute(PASS_COMMAND_ARGS, kSet, kMapMarker_Type);
}

static bool Cmd_SetBaseForm_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	result = 0;

	if (contObj)			// object is in a container
		return true;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form) && thisObj)
	{
		if (!thisObj->IsActor() && form && form->GetFormType() == BaseOf(thisObj)->GetFormType())
		{
			TESBoundObject* bound = dynamic_cast<TESBoundObject*>(form);
			if (bound)
			{
				result = 1;
				thisObj->SetObjectReference(bound);
			}
		}
	}

	return true;
}

static bool Cmd_GetParentCell_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj) return true;

	TESObjectCELL* currentCell = thisObj->GetParentCell();
	if (currentCell)
		*refResult = currentCell->GetFormID();

	return true;
}

static bool Cmd_GetParentWorldspace_Execute(COMMAND_ARGS)
{
	result = 0;

	if (!thisObj || !thisObj->GetParentCell() || !thisObj->GetParentCell()->GetWorldSpace()) return true;

	UInt32* refResult = (UInt32*)&result;
	*refResult = thisObj->GetParentCell()->GetWorldSpace()->GetFormID();

	return true;
}

static bool Cmd_GetProjectile_Execute(COMMAND_ARGS)
{
	UInt32 projType = 0;
	TESForm* formToMatch = NULL;
	float minLifetime = 9999.0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	Actor* actor = dynamic_cast<Actor*>(thisObj);
	if (!actor)
		return true;
	else if (!pPlayer)
		return true;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &projType, &minLifetime, &formToMatch))
	{
		ProjectileFinder finder(projType, actor, formToMatch);
		TESObjectCELL* pcCell = pPlayer->GetParentCell();
		if (!pcCell)
			return true;
		TESObjectREFR* curRef = CellScan(scriptObj, pcCell, 71, 3, true, false, false, &finder);
		TESObjectREFR* foundRef = NULL;
		while (curRef)
		{
			if (finder.curLifetime <= minLifetime)
			{
				foundRef = curRef;
				minLifetime = finder.curLifetime;
				if (minLifetime == 0)
					break;
			}
			curRef = CellScan(scriptObj, pcCell, 71, 3, false, false, false, &finder);
		}

		if (foundRef)
		{
			*refResult = foundRef->GetFormID();
			if (IsConsoleMode())
				Console_Print("GetProjectile >> (%08x)", *refResult);
		}
	}

	return true;
}

static bool Cmd_Activate2_Execute(COMMAND_ARGS)
{
	ResetActivationRecurseDepth();
	return Script::ActivateFunction(PASS_COMMAND_ARGS);
}

static bool Cmd_IsRefDeleted_Execute(COMMAND_ARGS)
{
	TESObjectREFR* refr = NULL;
	result = 1;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &refr) && refr && !RefIsDeleted(refr))
		result = 0;

	return true;
}

static bool Cmd_GetTeleportCellName_Execute(COMMAND_ARGS)
{
	// useful for doors to exterior cells, which may not be loaded in memory
	BSStringT<char> strName("");

	if (thisObj) {
		DoorTeleportData* tele = thisObj->GetTeleport();
		if (tele && tele->GetLinkedDoor())
			tele->GetLinkedDoor()->GetMapNameForLocation(strName);
	}

	AssignToStringVar(PASS_COMMAND_ARGS, strName.c_str());
	return true;
}

// OBSE's TESObjectREFR::Update3D
static bool Update3D(TESObjectREFR* refr)
{
	if (refr == pPlayer) {
		// OBSE rebuilt the third person skeleton only
		if (!pPlayer->Is3rdPerson())
			return false;
		BaseProcess* proc = pPlayer->GetCurrentAIProcess();
		if (!proc)
			return false;
		bBipedAnimUpdateSkins = true;
		proc->Set3DUpdateFlag(1);
		proc->Update3dModel(pPlayer);
		bBipedAnimUpdateSkins = false;
		return true;
	}

	refr->Set3D(NULL);
	pModelLoader->QueueReference(refr, IO_TASK_PRIORITY_VERY_HIGH);
	return true;
}

static bool Cmd_Update3D_Execute(COMMAND_ARGS)
{
	if (thisObj) {
		if (Update3D(thisObj)) {
			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_GetBoundingBox_Execute(COMMAND_ARGS)
{
	UInt32 arrID = 0;
	if (thisObj) {
		MobileObject* mob = dynamic_cast<MobileObject*>(thisObj);
		if (mob) {
			MiddleHighProcess* proc = dynamic_cast<MiddleHighProcess*>(mob->GetCurrentAIProcess());
			if (proc) {
				BSBound* bound = proc->GetBSBound();
				if (bound) {
					arrID = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());

					ArrayID centerID = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
					g_ArrayMap.SetElementNumber(centerID, "x", bound->GetCenter().x);
					g_ArrayMap.SetElementNumber(centerID, "y", bound->GetCenter().y);
					g_ArrayMap.SetElementNumber(centerID, "z", bound->GetCenter().z);

					ArrayID extentID = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
					g_ArrayMap.SetElementNumber(extentID, "x", bound->GetExtents().x);
					g_ArrayMap.SetElementNumber(extentID, "y", bound->GetExtents().y);
					g_ArrayMap.SetElementNumber(extentID, "z", bound->GetExtents().z);

					g_ArrayMap.SetElementArray(arrID, "center", centerID);
					g_ArrayMap.SetElementArray(arrID, "extent", extentID);
				}
			}
		}
	}

	result = arrID;
	return true;
}

static bool Cmd_SetOwner_Execute(COMMAND_ARGS)
{
	bool bChanged = false;
	if (thisObj) {
		TESForm* owner = NULL;
		if (ExtractArgs(PASS_EXTRACT_ARGS, &owner)) {
			ExtraOwnership* xOwner = GetXData<ExtraOwnership>(thisObj->GetExtra(), EXTRA_OWNERSHIP);
			if (xOwner) {
				bChanged = true;
				if (owner)
					xOwner->pOwner = owner;
				else
					thisObj->GetExtra()->RemoveExtra(xOwner, true);
			}
			else if (owner) {
				bChanged = true;
				thisObj->GetExtra()->AddExtra(new ExtraOwnership(owner));
			}	// else don't change anything
		}
	}

	if (bChanged) {
		result = 1;
	}

	return true;
}

static bool Cmd_GetBoundingRadius_Execute(COMMAND_ARGS)
{
	NiAVObject* node = thisObj ? thisObj->TESObjectREFR::Get3D() : NULL;
	if (node)
		result = node->GetWorldBound().GetRadius();
	else
		result = -1.0;

	if (IsConsoleMode()) {
		Console_Print("GetBoundingRadius >> %.2f", result);
	}

	return true;
}

// The _T commands run the vanilla command without setting the change flag, so the change is not saved.

// Script::SetPosFunction without CHANGE_REFR_MOVE
static bool Cmd_SetPos_T_Execute(COMMAND_ARGS)
{
	char cAxis = 0;
	float fPos = 0.0f;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &cAxis, &fPos))
		return false;
	if (thisObj)
	{
		NiPoint3 pos = thisObj->GetLocationOnReference();
		switch (cAxis)
		{
		case 'X':
			pos.x = fPos;
			break;
		case 'Y':
			pos.y = fPos;
			break;
		case 'Z':
			pos.z = fPos;
			break;
		}
		thisObj->GetData()->Location = pos;
		MobileObject* pmob = dynamic_cast<MobileObject*>(thisObj);
		if (pmob)
		{
			bhkCharacterController* pcon = pmob->GetCharController();
			if (pcon && pcon->getState() != 4)
				pcon->SetPosition(pos);
		}
		NiNode* obj3D = (NiNode*)thisObj->Get3D();
		if (obj3D)
		{
			obj3D->SetTranslate(pos);
			bhkNiCollisionObject::ResetSim(obj3D, 1);
			obj3D->Update(0.0f, false);
		}
	}
	return true;
}

// Script::SetOwnershipFunction without CHANGE_OBJECT_EXTRA_OWNER
static bool Cmd_SetOwnership_T_Execute(COMMAND_ARGS)
{
	TESForm* powner = NULL;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &powner))
		return false;
	if (!powner)
		powner = pPlayer->GetObjectReference();
	if (thisObj)
		thisObj->GetExtra()->SetOwnership(powner);
	return true;
}

// Script::ClearOwnershipFunction without CHANGE_OBJECT_EXTRA_OWNER
static bool Cmd_ClearOwnership_T_Execute(COMMAND_ARGS)
{
	if (thisObj)
		thisObj->GetExtra()->RemoveOwnership();
	return true;
}

static bool Cmd_HasEffectShader_Execute(COMMAND_ARGS)
{
	TESEffectShader* shader = NULL;
	result = 0.0;

	if (thisObj && ExtractArgs(PASS_EXTRACT_ARGS, &shader) && shader) {
		UInt32 count = 0;
		for (BSSimpleList<NiPointer<BSTempEffect> >* node = &PRIV(&g_processManager, ProcessLists_MagicEffectList); node; node = node->m_pkNext)
		{
			MagicShaderHitEffect* mgsh = dynamic_cast<MagicShaderHitEffect*>((BSTempEffect*)node->m_item);
			if (mgsh && mgsh->GetTarget() == thisObj && mgsh->GetEffectShader() == shader)
				count++;
		}
		result = count;
	}

	return true;
}

static bool Cmd_IsInOblivion_Execute(COMMAND_ARGS)
{
	result = 0.0;

	if (thisObj && thisObj->GetParentCell() && thisObj->GetParentCell()->GetOblivion())
		result = 1.0;

	return true;
}

static bool Cmd_GetTimeLeft_Execute(COMMAND_ARGS)
{
	result = 0.0;
	if (thisObj) {
		ExtraTimeLeft* xTime = GetXData<ExtraTimeLeft>(thisObj->GetExtra(), EXTRA_TIMELEFT);
		if (xTime) {
			result = xTime->fTime;
		}
		else {
			// return base light duration
			TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(BaseOf(thisObj));
			if (light) {
				result = PRIV(light, TESObjectLIGH_data).time;
			}
		}
	}

	if (IsConsoleMode()) {
		Console_Print("GetTimeLeft >> %.2f", result);
	}

	return true;
}

static bool Cmd_SetTimeLeft_Execute(COMMAND_ARGS)
{
	if (thisObj && BaseOf(thisObj)->GetFormType() == kFormType_Light) {
		float time = 0.0;
		if (ExtractArgs(PASS_EXTRACT_ARGS, &time)) {
			thisObj->GetExtra()->SetTimeLeft(time);
		}
	}

	return true;
}

#endif

CommandInfo kCommandInfo_GetTravelHorse =
{
	"GetTravelHorse",
	"",
	0,
	"returns the travel horse of the reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetTravelHorse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetTravelHorse =
{
	"SetTravelHorse",
	"",
	0,
	"sets the travel horse of the reference",
	1,
	1,
	kParams_OneObjectRef,
	HANDLER(Cmd_SetTravelHorse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetOpenKey =
{
	"GetOpenKey",
	"GetKey",
	0,
	"returns the key used to unlock the calling object",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetOpenKey_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOpenKey =
{
	"SetOpenKey",
	"SetKey",
	0,
	"sets the key used to unlock the calling object",
	1,
	1,
	kParams_OneInventoryObject,
	HANDLER(Cmd_SetOpenKey_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetParentCellOwner =
{
	"GetParentCellOwner",
	"GetCellOwner",
	0,
	"returns the owner of the calling reference's cell",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetParentCellOwner_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetOwner =
{
	"GetOwner",
	"",
	0,
	"returns the owner of the calling reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetOwner_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneActor[1] =
{
	{	"actor reference",	 kParamType_Actor,	0	},
};

CommandInfo kCommandInfo_GetOwningFactionRequiredRank =
{
	"GetOwningFactionRequiredRank",
	"GetOwningFactionRank",
	0,
	"returns the required rank for ownership of the calling reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetOwningFactionRequiredRank_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetParentCellOwningFactionRequiredRank =
{
	"GetParentCellOwningFactionRequiredRank",
	"GetCellFactionRank",
	0,
	"returns the required rank for ownership of the calling reference's cell",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetParentCellOwningFactionRequiredRank_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
CommandInfo kCommandInfo_SetOwningFactionRequiredRank =
{
	"SetOwningFactionRequiredRank",
	"SetOwningFactionRank",
	0,
	"sets the required rank for ownership of the calling reference",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetOwningFactionRequiredRank_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
CommandInfo kCommandInfo_SetParentCellOwningFactionRequiredRank =
{
	"SetParentCellOwningFactionRequiredRank",
	"SetCellFactionRank",
	0,
	"sets the required rank for ownership of the calling reference's cell",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetParentCellOwningFactionRequiredRank_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneNPC[1] =
{
	{	"NPC",	kParamType_NPC,	0	},
};

CommandInfo kCommandInfo_IsOffLimits =
{
	"IsOffLimits", "IsIllegal",
	0,
	"returns true if activating the calling reference would result in a crime for the actor",
	1,
	1,
	kParams_OneOptionalNPC,
	HANDLER(Cmd_IsOffLimits_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsLoadDoor =
{
	"IsLoadDoor", "",
	0,
	"returns 1 if the calling reference is a load door",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsLoadDoor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetLinkedDoor =
{
	"GetLinkedDoor", "",
	0,
	"returns the door to which the calling reference is linked",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetLinkedDoor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTeleportCell =
{
	"GetTeleportCell", "",
	0,
	"returns the cell to which the calling door reference teleports",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetTeleportCell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetFirstRef[4] =
{
	{	"form type",			kParamType_Integer,	1	},
	{	"cell depth",			kParamType_Integer,	1	},
	{	"include taken refs",	kParamType_Integer,	1	},
	{	"include deleted refs",	kParamType_Integer,	1	},
};

CommandInfo kCommandInfo_GetFirstRef =
{
	"GetFirstRef", "",
	0,
	"returns the first reference of the specified type in the current cell",
	0,
	4,
	kParams_GetFirstRef,
	HANDLER(Cmd_GetFirstRef_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNextRef =
{
	"GetNextRef", "",
	0,
	"returns the next reference of a given type in the  current cell",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetNextRef_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumRefs =
{
	"GetNumRefs", "",
	0,
	"returns the number of references of a given type in the current cell",
	0,
	4,
	kParams_GetFirstRef,
	HANDLER(Cmd_GetNumRefs_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetFirstRefInCell[5] =
{
	{	"cell",					kParamType_Cell,	0	},
	{	"form type",			kParamType_Integer,	1	},
	{	"cell depth",			kParamType_Integer,	1	},
	{	"include taken refs",	kParamType_Integer,	1	},
	{	"include deleted refs",	kParamType_Integer,	1	},
};

CommandInfo kCommandInfo_GetFirstRefInCell =
{
	"GetFirstRefInCell", "",
	0,
	"returns the first reference of the specified type in the specified cell",
	0,
	5,
	kParams_GetFirstRefInCell,
	HANDLER(Cmd_GetFirstRefInCell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumRefsInCell =
{
	"GetNumRefsInCell", "",
	0,
	"returns the number of references of a given type in the specified cell",
	0,
	5,
	kParams_GetFirstRefInCell,
	HANDLER(Cmd_GetNumRefsInCell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsPersistent =
{
	"IsPersistent", "",
	0,
	"returns true if the reference is persistent",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsPersistent_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetPersistent =
{
	"SetPersistent", "",
	0,
	"sets the persistence of the calling reference",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetPersistent_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumChildRefs =
{
	"GetNumChildRefs", "", 0,
	"returns the number of enable state children for the calling reference",
	1, 0, NULL,
	HANDLER(Cmd_GetNumChildRefs_Execute),
	Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_GetNthChildRef =
{
	"GetNthChildRef", "", 0,
	"returns the nth enable state child for the calling reference",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthChildRef_Execute),
	Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_SetScaleEX =
{
	"SetScaleEX", "", 0,
	"sets scale of the calling reference above or below limits of setScale",
	1,
	1,
	kParams_OneFloat,
	HANDLER(Cmd_SetScaleEX_Execute),
	Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_IsActivatable =
{
	"IsActivatable", "",
	0,
	"returns 1 if the calling reference can be activated",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsActivatable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsHarvested =
{
	"IsHarvested", "",
	0,
	"returns 1 if the calling flora reference has been harvested",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsHarvested_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetHarvested =
{
	"SetHarvested", "",
	0,
	"sets the harvested flag on the calling flora reference",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetHarvested_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_HasBeenPickedUp =
{
	"HasBeenPickedUp",
	"IsTaken",
	0,
	"returns 1 if the calling reference has been placed in an inventory",
	1,
	0,
	NULL,
	HANDLER(Cmd_HasBeenPickedUp_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetProjectileType =
{
	"GetProjectileType",
	"",
	0,
	"returns the type of the calling projectile",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetProjectileType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetMagicProjectileSpell =
{
	"GetMagicProjectileSpell",
	"GetMPSpell",
	0,
	"returns the spell associated with the projectile",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetMagicProjectileSpell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetArrowProjectileEnchantment =
{
	"GetArrowProjectileEnchantment",
	"GetAPEnch",
	0,
	"returns the enchantment on the calling arrow projectile",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetArrowProjectileEnchantment_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetArrowProjectileBowEnchantment =
{
	"GetArrowProjectileBowEnchantment",
	"GetAPBowEnch",
	0,
	"returns the bow enchantment on the calling arrow projectile",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetArrowProjectileBowEnchantment_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetArrowProjectilePoison =
{
	"GetArrowProjectilePoison",
	"GetAPPoison",
	0,
	"returns the poison on the calling arrow projectile",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetArrowProjectilePoison_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetProjectileSource =
{
	"GetProjectileSource",
	"",
	0,
	"returns the source of the calling projectile",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetProjectileSource_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetMagicProjectileSpell =
{
	"SetMagicProjectileSpell",
	"SetMPSpell",
	0,
	"sets the spell associated with the calling magic projectile",
	1,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_SetMagicProjectileSpell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

/*
CommandInfo kCommandInfo_SetProjectileSource =
{
	"SetProjectileSource",
	"",
	0,
	"sets the source of the calling projectile to the specified actor",
	1,
	1,
	kParams_OneActor,
	HANDLER(Cmd_SetProjectileSource_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
*/

CommandInfo kCommandInfo_ClearProjectileSource =
{
	"ClearProjectileSource",
	"",
	0,
	"removes information about the source of the calling projectile",
	1,
	0,
	NULL,
	HANDLER(Cmd_ClearProjectileSource_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetRefCount =
{
	"GetRefCount",
	"",
	0,
	"returns the count in a stacked reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetRefCount_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetRefCount =
{
	"SetRefCount",
	"",
	0,
	"sets the count on a stacked reference",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetRefCount_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetSound[2] =
{
	{	"sound",	kParamType_Sound,			0	},
	{	"object",	kParamType_InventoryObject,	1	},
};

CommandInfo kCommandInfo_GetOpenSound =
{
	"GetOpenSound",
	"",
	0,
	"returns the open sound for a container or door",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetOpenSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCloseSound =
{
	"GetCloseSound",
	"",
	0,
	"returns the close sound for a container or door",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetCloseSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetLoopSound =
{
	"GetLoopSound",
	"",
	0,
	"returns the loop sound for an object",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetLoopSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOpenSound =
{
	"SetOpenSound",
	"",
	0,
	"sets the open sound for a container or door",
	0,
	2,
	kParams_SetSound,
	HANDLER(Cmd_SetOpenSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCloseSound =
{
	"SetCloseSound",
	"",
	0,
	"sets the close sound for a container or door",
	0,
	2,
	kParams_SetSound,
	HANDLER(Cmd_SetCloseSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetLoopSound =
{
	"SetLoopSound",
	"",
	0,
	"sets the looping sound for an object",
	0,
	2,
	kParams_SetSound,
	HANDLER(Cmd_SetLoopSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(SetPlayerProjectile,
			   sets the player as the source of the projectile,
			   1,
			   0,
			   NULL);

CommandInfo kCommandInfo_SetHasBeenPickedUp =
{
	"SetHasBeenPickedUp",
	"SetTaken",
	0,
	"toggles the 'taken' flag on a reference",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetHasBeenPickedUp_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(DeleteReference,
			   deletes a dynamic reference,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(SetProjectileSource,
			   sets the source of a projectile,
			   1,
			   1,
			   kParams_OneActorRef);

static ParamInfo kParams_OneOptionalMagicItem[1] =
{
	{	"enchantment",	kParamType_MagicItem,	1	},
};

DEFINE_COMMAND(SetArrowProjectileEnchantment,
			   sets the enchantment on an arrow projectile,
			   1,
			   1,
			   kParams_OneOptionalMagicItem);

DEFINE_COMMAND(SetArrowProjectileBowEnchantment,
			   sets the bow enchantment on an arrow projectile,
			   1,
			   1,
			   kParams_OneOptionalMagicItem);

DEFINE_COMMAND(SetArrowProjectilePoison,
			   sets the poison on an arrow projectile,
			   1,
			   1,
			   kParams_OneOptionalInventoryObject);

DEFINE_COMMAND(GetProjectileSpeed,
			   returns the speed of a projectile,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(GetProjectileDistanceTraveled,
			   returns the distance traveled by a projectile,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(GetProjectileLifetime,
			   returns the length of time a projectile has existed,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(SetProjectileSpeed,
			   sets the speed of a projectile - this may not work as expected,
			   1,
			   1,
			   kParams_OneFloat);

DEFINE_COMMAND(IsMapMarkerVisible,
			   returns true if the map marker is visible on the map,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(SetMapMarkerVisible,
			   toggles the visible flag on a map marker,
			   1,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(CanTravelToMapMarker,
			   returns true if the map marker can be traveled to,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(SetCanTravelToMapMarker,
			   toggles the can travel flag on the map marker,
			   1,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(GetMapMarkerType,
			   returns the type of the map marker,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(SetMapMarkerType,
			   sets the type of the map marker,
			   1,
			   1,
			   kParams_OneInt);

DEFINE_COMMAND(SetBaseForm,
			   sets the baseform of a reference to another form of the same type,
			   1,
			   1,
			   kParams_OneInventoryObject);

static ParamInfo kParams_GetProjectile[3] =
{
	{	"type",			kParamType_Integer,			1	},
	{	"maxLifetime",	kParamType_Float,			1	},
	{	"formToMatch",	kParamType_InventoryObject,	1	},
};

DEFINE_COMMAND(GetProjectile,
			   returns the most recent projectile fired by the calling actor,
			   1,
			   3,
			   kParams_GetProjectile);

static ParamInfo kParams_Activate[] =
{
	{	"ObjectReferenceID",	kParamType_ObjectRef, 1 },
	{	"Integer",				kParamType_Integer,	  1 },
};

DEFINE_COMMAND(Activate2,
			   activates the calling object circumventing hard-coded limit on recursive Activate calls,
			   1, 2, kParams_Activate);

DEFINE_COMMAND(IsRefDeleted, returns true if the calling object has been deleted by a plugin, 0, 1, kParams_OneObjectRef);

CommandInfo kCommandInfo_GetParentCell =
{
	"GetParentCell",
	"gcel",
	0,
	"returns a ref to the cell the object is in",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetParentCell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetParentWorldspace =
{
	"GetParentWorldspace",
	"",
	0,
	"returns a ref to the worldspace the object is in",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetParentWorldspace_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetDoorTeleportX, returns x-coord to which the door teleports, 1, 0, NULL);
DEFINE_COMMAND(GetDoorTeleportY, returns y-coord to which the door teleports, 1, 0, NULL);
DEFINE_COMMAND(GetDoorTeleportZ, returns z-coord to which the door teleports, 1, 0, NULL);
DEFINE_COMMAND(GetDoorTeleportRot, returns z rotation to which the door teleports, 1, 0, NULL);

static ParamInfo kParams_SetDoorTeleport[6] =
{
	{	"linkedDoor",	kParamType_ObjectRef,	0	},
	{	"x",			kParamType_Float,		1	},
	{	"y",			kParamType_Float,		1	},
	{	"z",			kParamType_Float,		1	},
	{	"rot",			kParamType_Float,		1	},
	{	"temporary",	kParamType_Integer,		1	},
};

DEFINE_COMMAND(SetDoorTeleport, sets the linked door and coordinates to which the door teleports, 0, 6, kParams_SetDoorTeleport);
DEFINE_COMMAND(GetTeleportCellName, returns the name of the cell to which a door teleports, 1, 0, NULL);
DEFINE_COMMAND(Update3D, updates the visual representation of the calling reference, 1, 0, NULL);

DEFINE_COMMAND(GetBoundingBox, returns a stringmap representing the calling objects axis-aligned bounding box, 1, 0, NULL);

static ParamInfo kParams_OneOptionalOwner[1] =
{
	{	"owner",	kParamType_Owner,	1	},
};

DEFINE_COMMAND(SetOwner, sets the owner of the calling reference to the specified base actor or faction. If the argument is omitted all ownership will be removed, 1, 1, kParams_OneOptionalOwner);

DEFINE_COMMAND(GetBoundingRadius, returns the radius of the objects bounding sphere, 1, 0, NULL);

static ParamInfo kParams_SetPos[2] = {
	{	"axis",	kParamType_Axis,	0	},
	{	"pos",	kParamType_Float,	0	},
};

DEFINE_COMMAND(SetPos_T, like setPos but change in position not saved, 1, 2, kParams_SetPos);
DEFINE_COMMAND(SetOwnership_T, like SetOwnership but change not saved, 1, 1, kParams_OneOptionalOwner);
DEFINE_COMMAND(ClearOwnership_T, like ClearOwnership but change not saved, 1, 0, NULL);

static ParamInfo kParams_OneEffectShader[1] =
{
	{ "effectShader",	kParamType_EffectShader,	0	},
};

DEFINE_COMMAND(HasEffectShader, returns 1 if the reference is playing the effect shader, 1, 1, kParams_OneEffectShader);
DEFINE_COMMAND(IsInOblivion, returns 1 if the reference is in Oblivion, 1, 0, NULL);

DEFINE_COMMAND(GetTimeLeft, returns the time left for the light reference, 1, 0, NULL);
DEFINE_COMMAND(SetTimeLeft, sets the time left for the light reference, 1, 1, kParams_OneFloat);

DEFINE_COMMAND(LinkToDoor, links the caling door reference with the specified door reference, 1, 1, kParams_OneObjectRef);
