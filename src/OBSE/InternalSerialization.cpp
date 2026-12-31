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

void SaveModList(OBSESerializationInterface* obse)
{
	UInt8 modCount = (UInt8)GetActiveModCount();

	obse->OpenRecord('MODS', 0);
	obse->WriteRecordData(&modCount, sizeof(modCount));
	for (UInt32 i = 0; i < modCount; i++)
	{
		const char* modName = GetNthModName(i);
		UInt16 nameLen = strlen(modName);
		obse->WriteRecordData(&nameLen, sizeof(nameLen));
		obse->WriteRecordData(modName, nameLen);
	}
}

static UInt8	s_preloadModRefIDs[0x100];
static UInt8	s_numPreloadMods = 0;
static bool		s_preloaded = false;
static bool		s_hadGameSession = false;

bool ReadModListFromCoSave(OBSESerializationInterface * intfc)
{
	_MESSAGE("Reading mod list from co-save");

	std::string name;
	UInt16 nameLen = 0;

	intfc->ReadRecordData(&s_numPreloadMods, sizeof(s_numPreloadMods));
	for (UInt32 i = 0; i < s_numPreloadMods; i++) {
		nameLen = 0;
		intfc->ReadRecordData(&nameLen, sizeof(nameLen));
		name.assign(nameLen, '\0');
		UInt32 nRead = nameLen ? intfc->ReadRecordData(&name[0], nameLen) : 0;
		name.resize(nRead);

		s_preloadModRefIDs[i] = GetModIndexByName(name.c_str());
	}
	return true;
}

bool ReadModListFromSaveGame(const char* path)
{
	_MESSAGE("Reading mod list from savegame");

	IFileStream savefile;
	if (!savefile.Open(path)) {
		_MESSAGE("Couldn't open .ess file when attempting to read plugin list");
		return false;
	}
	else {
		static const UInt32 kSaveHeaderSizeOffset = 34;
		savefile.SetOffset(kSaveHeaderSizeOffset);
		UInt32 headerSize = savefile.Read32();
		savefile.SetOffset(headerSize + kSaveHeaderSizeOffset + sizeof(UInt32));

		s_numPreloadMods = savefile.Read8();
		char pluginName[0x100];
		for (UInt32 i = 0; i < s_numPreloadMods; i++) {
			UInt8 nameLen = savefile.Read8();
			savefile.ReadBuf(pluginName, nameLen);
			pluginName[nameLen] = 0;
			_MESSAGE("Save file contains plugin %s", pluginName);
			s_preloadModRefIDs[i] = GetModIndexByName(pluginName);
		}

		savefile.Close();
	}

	return true;
}

UInt8 ResolveModIndexForPreload(UInt8 modIndexIn)
{
	return (modIndexIn < s_numPreloadMods) ? s_preloadModRefIDs[modIndexIn] : 0xFF;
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
	while (dataLen >= sizeof(UInt8)) {
		UInt8 globId = 0;
		if (obse->ReadRecordData (&globId, sizeof (globId)) < sizeof(globId))
			break;
		dataLen -= sizeof (globId);

		switch (globId) {
			case kOBSEGlobal_MovementSpeedModifier:
				{
					if (dataLen < sizeof(double)) {
						dataLen = 0;
						break;
					}
					double mod = 0;
					obse->ReadRecordData (&mod, sizeof (mod));
					dataLen -= sizeof (mod);
					ModPlayerMovementSpeed (mod, true);
				}
				break;
			case kOBSEGlobal_SpellEffectivenessModifier:
				{
					if (dataLen < sizeof(double)) {
						dataLen = 0;
						break;
					}
					double mod = 0;
					obse->ReadRecordData (&mod, sizeof (mod));
					dataLen -= sizeof (mod);
					ModPlayerSpellEffectiveness (mod, true);
				}
				break;
			default:
				_MESSAGE ("ReadGlobals >> Unexpected global ID %d\n", globId);
				dataLen = 0;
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
	if (s_hadGameSession) {
		// Starting a new game (or loading a save without a .obse co-save) after an active session:
		// clear all string/array vars so the previous session's data cannot leak into the new playthrough.
		g_ArrayMap.Reset(&g_OBSESerializationInterface);
		g_StringMap.Reset(&g_OBSESerializationInterface);
	}
	else {
		// First new game from main menu: preserve any vars created by main-menu quest scripts.
		g_ArrayMap.Clean();
		g_StringMap.Clean();
		s_hadGameSession = true;
	}
}

void Core_PostLoadCallback(bool bLoadSucceeded)
{
	if (s_preloaded) {
		g_ArrayMap.PostLoad(bLoadSucceeded);
		g_StringMap.PostLoad(bLoadSucceeded);
		s_preloaded = false;
	}
	if (bLoadSucceeded)
		s_hadGameSession = true;
}

void Core_PreloadCallback(void * reserved)
{
	// reset refID fixup table. if save made prior to 0019, this will remain empty
	s_numPreloadMods = 0;	// no need to zero out table - unloaded mods will be set to 0xFF below

	OBSESerializationInterface* intfc = &g_OBSESerializationInterface;

	g_ArrayMap.Preload();
	g_StringMap.Preload();
	s_preloaded = true;

	UInt32 type, version, length;

	while (intfc->GetNextRecordInfo(&type, &version, &length)) {
		switch (type) {
			case 'MODS':
				// as of 0019 mod list stored in co-save
				ReadModListFromCoSave(intfc);
				break;
			case 'STVS':
				if (!s_numPreloadMods) {
					// pre-0019 co-save doesn't contain mod list, read from .ess instead
					ReadModListFromSaveGame((const char*)reserved);
				}

				g_StringMap.Load(intfc);
				break;
			case 'ARVS':
				if (!s_numPreloadMods) {
					// pre-0019 co-save doesn't contain mod list, read from .ess instead
					ReadModListFromSaveGame((const char*)reserved);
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
