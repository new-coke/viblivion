#include "OBSE/obse_prefix.h"
#include "OBSE/ModTable.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameData.h"

ModTable ModTable::s_modTable;

ModTable::ModTable ()
{
	//
}

ModTable& ModTable::Get ()
{
	return s_modTable;
}

// <Modified from original>
bool ModTable::SetAlias (const std::string& name, UInt32 modIndex)
{
	if (PluginFormID::Invalid == modIndex
		|| 0 == modIndex
		|| PluginFormID::Invalid != GetModIndex (name))
		return false;

	m_aliasMap[name] = modIndex;
	return true;
}

// <Modified from original>
bool ModTable::IsModLoaded (const std::string& name)
{
	// loaded, or an alias of a loaded mod
	return PluginFormID::Invalid != GetModIndex (name);
}

// <Modified from original>
UInt32 ModTable::GetModIndex (const std::string& name)
{
	UInt32 index = GetModIndexByName (name.c_str ());
	if (PluginFormID::Invalid == index)
	{
		AliasMap::const_iterator iter = m_aliasMap.find (name);
		if (m_aliasMap.end () != iter)
			index = iter->second;
	}

	return index;
}

// <Modified from original>
std::string ModTable::GetAlias (const std::string& actualName)
{
	UInt32 index = GetModIndex (actualName);
	if (PluginFormID::Invalid != index)
		return GetNthModName (index);
	else
		return "";
}

