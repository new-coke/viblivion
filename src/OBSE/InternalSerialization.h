#include "OBSE/obse_prefix.h"
#pragma once
#include "OBSE/Serialization.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"

void Core_PostLoadCallback(bool bLoadSucceeded);
UInt32 ResolveModIndexForPreload(UInt32 index);
UInt32 ResolveFormIDForPreload(UInt32 id);
void Init_CoreSerialization_Callbacks();