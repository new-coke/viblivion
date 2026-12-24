#include "OBSE/obse_prefix.h"
#include <map>
#include "OBSE/InternalSerialization.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/GameData.h"
#include "OBSE/common/IFileStream.h"
#include <algorithm>
#include <string>
#include "OBSE/Script.h"
#include "OBSE/Hooks_Gameplay.h"

#include "TESShared/PluginSaveMap.h"

static PluginSaveMap preloadPlugins;
static bool havePreloadPlugins = false;

// <Modified from original>
void SaveModList(OBSESerializationInterface* obse)
{
    const UInt32 count = GetActiveModCount();
    const bool classic = PluginSaveMap::CanWriteOriginal(count);
    obse->OpenRecord('MODS', classic ? 0 : 1);
    PluginSaveMap::Write([&](const void* data, UInt32 size) {
        obse->WriteRecordData(data, size);
    }, classic ? PluginSaveMap::OriginalOBSE : PluginSaveMap::Extended, count, GetNthActiveModName);
}

// <Modified from original>
bool ReadModListFromCoSave(OBSESerializationInterface* intfc, UInt32 version)
{
    if (version > 1) return false;
    return preloadPlugins.Read([&](void* data, UInt32 size) {
        return intfc->ReadRecordData(data, size) == size;
    }, version ? PluginSaveMap::Extended : PluginSaveMap::OriginalOBSE, GetModIndexByName);
}

// <Modified from original>
bool ReadModListFromSaveGame(const char* path)
{
    IFileStream file;
    if (!file.Open(path) || file.GetLength() < 38) return false;
    file.SetOffset(12);
    UInt8 major = file.Read8();
    UInt8 minor = file.Read8();
    if (major > PluginSaveMap::ExtendedRegionSaveVersion) return false;
    file.SetOffset(minor >= 0x52 ? 34 : 14);
    UInt32 size = file.Read32();
    if (size > file.GetRemain()) return false;
    file.Skip(size);
    return preloadPlugins.Read([&](void* data, UInt32 length) {
        if (length > file.GetRemain()) return false;
        file.ReadBuf(data, length);
        return true;
    }, PluginSaveMap::ESSFormat(major), GetModIndexByName);
}

// <Modified from original>
UInt32 ResolveModIndexForPreload(UInt32 index)
{
    return havePreloadPlugins ? preloadPlugins.CurrentSlot(index) : PluginFormID::Invalid;
}

UInt32 ResolveFormIDForPreload(UInt32 id)
{
    return havePreloadPlugins ? preloadPlugins.Resolve(id) : 0;
}

// values of obse global data which can be persisted in the co-savefc0d5400  
enum {
	kOBSEGlobal_MovementSpeedModifier,
	kOBSEGlobal_SpellEffectivenessModifier,
	// anything else?

	kOBSEGlobal_MAX
};

// when the game is saved, save any persistent global data
void SaveGlobals (OBSESerializationInterface* obse)
{
	UInt8 globId;
	obse->OpenRecord('GLOB', 0);
	double mvmtSpeedMod = GetPersistentPlayerMovementSpeedModifier ();
	if (0.0 != mvmtSpeedMod)
	{
		globId = kOBSEGlobal_MovementSpeedModifier;
		obse->WriteRecordData (&globId, sizeof (globId));
		obse->WriteRecordData (&mvmtSpeedMod, sizeof(mvmtSpeedMod));
	}

	double effMod = GetPersistentPlayerSpellEffectivenessModifier ();
	if (0.0 != effMod)
	{
		globId = kOBSEGlobal_SpellEffectivenessModifier;
		obse->WriteRecordData (&globId, sizeof (globId));
		obse->WriteRecordData (&effMod, sizeof (effMod));
	}
}

// after a game is loaded, read and apply any persistent global data
void ReadGlobals (OBSESerializationInterface* obse, UInt32 dataLen)
{
	_MESSAGE ("Reading globals\n");
	while (dataLen > 0) {
		UInt8 globId;
		obse->ReadRecordData (&globId, sizeof (globId));
		dataLen -= sizeof (globId);

		switch (globId) {
			case kOBSEGlobal_MovementSpeedModifier:
				{
					double mod;
					obse->ReadRecordData (&mod, sizeof (mod));
					dataLen -= sizeof (mod);
					ModPlayerMovementSpeed (mod, true);
				}
				break;
			case kOBSEGlobal_SpellEffectivenessModifier:
				{
					double mod;
					obse->ReadRecordData (&mod, sizeof (mod));
					dataLen -= sizeof (mod);
					ModPlayerSpellEffectiveness (mod, true);
				}
				break;
			default:
				_MESSAGE ("ReadGlobals >> Unexpected global ID %d\n", globId);
				break;
		}
	}
}

// before a game is loaded, reset any persistent global data
void ResetGlobals ()
{
	double mod = GetPersistentPlayerMovementSpeedModifier ();
	if (0.0 != mod)
	{
		// only apply if non-zero, to avoid needlessly enabling the hook
		ModPlayerMovementSpeed (-1.0 * mod, true);
	}

	mod = GetPersistentPlayerSpellEffectivenessModifier ();
	if (0.0 != mod)
		ModPlayerSpellEffectiveness (-1.0 * mod, true);
}

/*******************************
*	Callbacks
*******************************/
void Core_SaveCallback(void * reserved)
{
	SaveModList(&g_OBSESerializationInterface);
	g_StringMap.Save(&g_OBSESerializationInterface);
	g_ArrayMap.Save(&g_OBSESerializationInterface);
	SaveGlobals (&g_OBSESerializationInterface);
}

void Core_LoadCallback(void * reserved)
{
	ResetGlobals ();

	OBSESerializationInterface* intfc = &g_OBSESerializationInterface;
	UInt32 type, version, length;

	while (intfc->GetNextRecordInfo(&type, &version, &length))
	{
		switch (type)
		{
		case 'STVS':
		case 'STVR':
		case 'STVE':
		case 'ARVS':
		case 'ARVR':
		case 'ARVE':
		case 'MODS':	
			break;		// processed during preload
		case 'GLOB':
			ReadGlobals (intfc, length);
			break;
		default:
			_MESSAGE("Unhandled chunk type in LoadCallback: %d", type);
			continue;
		}
	}
}

void Core_NewGameCallback(void * reserved)
{
	ResetGlobals ();
	g_ArrayMap.Clean();
	g_StringMap.Clean();

	// below are commented out because it is possible for quest scripts to create string/array vars during
	// main menu - in which case they would get obliterated when a new game is started.

}

void Core_PostLoadCallback(bool bLoadSucceeded)
{
	g_ArrayMap.PostLoad(bLoadSucceeded);
	g_StringMap.PostLoad(bLoadSucceeded);
}

// <Modified from original>
void Core_PreloadCallback(void * reserved)
{
	// this is invoked only if at least one other plugin registers a preload callback
	
	// reset refID fixup table. if save made prior to 0019, this will remain empty
	havePreloadPlugins = false;

	OBSESerializationInterface* intfc = &g_OBSESerializationInterface;

	g_ArrayMap.Preload();
	g_StringMap.Preload();

	UInt32 type, version, length;

	while (intfc->GetNextRecordInfo(&type, &version, &length)) {
		switch (type) {
			case 'MODS':
				// as of 0019 mod list stored in co-save
				havePreloadPlugins = ReadModListFromCoSave(intfc, version);
				break;
			case 'STVS':
				if (!havePreloadPlugins) {
					// pre-0019 co-save doesn't contain mod list, read from .ess instead
					havePreloadPlugins = ReadModListFromSaveGame((const char*)reserved);
				}

				g_StringMap.Load(intfc);
				break;
			case 'ARVS':
				if (!havePreloadPlugins) {
					// pre-0019 co-save doesn't contain mod list, read from .ess instead
					havePreloadPlugins = ReadModListFromSaveGame((const char*)reserved);
				}

				g_ArrayMap.Load(intfc);
				break;
			default:
				break;
		}
	}
}


void Init_CoreSerialization_Callbacks()
{
	Serialization::InternalSetSaveCallback(0, Core_SaveCallback);
	Serialization::InternalSetLoadCallback(0, Core_LoadCallback);
	Serialization::InternalSetNewGameCallback(0, Core_NewGameCallback);
	Serialization::InternalSetPreloadCallback(0, Core_PreloadCallback);
}
