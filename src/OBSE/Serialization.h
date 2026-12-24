#include "OBSE/obse_prefix.h"
#pragma once

#include "OBSE/PluginAPI.h"
#include "TESShared/PluginFormID.h"

extern OBSESerializationInterface	g_OBSESerializationInterface;

namespace Serialization
{

struct PluginCallbacks
{
	PluginCallbacks()
		:save(NULL), load(NULL), newGame(NULL), preload(NULL) { }

	OBSESerializationInterface::EventCallback	save;
	OBSESerializationInterface::EventCallback	load;
	OBSESerializationInterface::EventCallback	newGame;
	OBSESerializationInterface::EventCallback	preload;
	
	bool	hadData;
};

// plugin API
void	SetSaveCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);
void	SetLoadCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);
void	SetNewGameCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);
void	SetPreloadCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);

bool	WriteRecord(UInt32 type, UInt32 version, const void * buf, UInt32 length);
bool	OpenRecord(UInt32 type, UInt32 version);
bool	WriteRecordData(const void * buf, UInt32 length);

bool	GetNextRecordInfo(UInt32 * type, UInt32 * version, UInt32 * length);
bool	PeekNextRecordInfo(UInt32 * type, UInt32 * version, UInt32 * length);
UInt32	ReadRecordData(void * buf, UInt32 length);

UInt32 ResolveModIndex(UInt32 index);
// Only the original one-byte owner field uses FF for a dynamic script.
inline bool FitsLegacyOwner(UInt32 index)
{
	return index < PluginFormID::FirstExtended || index == PluginFormID::Created;
}

inline void WriteOwnerIndex(OBSESerializationInterface* intfc, UInt32 index, bool legacy)
{
	if (legacy)
	{
		const UInt8 owner = index == PluginFormID::Created ? 0xff : static_cast<UInt8>(index);
		intfc->WriteRecordData(&owner, sizeof(owner));
	}
	else
		intfc->WriteRecordData(&index, sizeof(index));
}

UInt32 ResolveOwnerIndex(UInt32 index, UInt32 fieldWidth);
bool	ResolveRefID(UInt32 refID, UInt32 * outRefID);

// internal event handlers
void	HandleSaveGame(const char * path);
void	HandleLoadGame(const char * path, OBSESerializationInterface::EventCallback PluginCallbacks::* callback = &PluginCallbacks::load);
void	HandleDeleteGame(const char * path);
void	HandleRenameGame(const char * oldPath, const char * newPath);
void	HandleNewGame(void);
void	HandlePreloadGame(const char* path);
void	HandlePostLoadGame(bool bLoadSucceeded);

void	InternalSetSaveCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);
void	InternalSetLoadCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);
void	InternalSetNewGameCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);
void	InternalSetPreloadCallback(PluginHandle plugin, OBSESerializationInterface::EventCallback callback);
}
