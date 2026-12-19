#include "OBSE/obse_prefix.h"
#pragma once
#include "OBSE/Serialization.h"
#include "OBSE/GameAPI.h"
#include "OBSE/VarMap.h"

// String changes layout:
//
//	STVS - empty chunk indicating start of strings block
//		STVR
//			modIndex (UInt8 in v0, UInt32 in v1 and v2)
//			UInt32 stringID
//			length in encoded bytes (UInt16 in v0/v1, UInt32 in v2)
//			char data[length]
//		[STVR]
//		...
//	STVE - empty chunk indicating end of strings block
//
// Strings are discarded on load if the mod which created them is no longer present.

class StringVar
{
	std::wstring data;
	UInt32		owningModIndex;
	std::unique_ptr<const char[]> multibyte_ptr;
	UInt32	multibyte_len = 0;
	bool modified = true;
public:
	StringVar(const char* in_data, UInt32 ownerSlot);

	void		Set(const char* newString);
	SInt32		Compare(char* rhs, bool caseSensitive);
	void		Insert(const char* subString, UInt32 insertionPos);
	UInt32		Find(char* subString, UInt32 startPos, UInt32 numChars, bool bCaseSensitive = false);	//returns position of substring
	UInt32		Count(char* subString, UInt32 startPos, UInt32 numChars, bool bCaseSensitive = false);
	UInt32		Replace(char* toReplace, const char* replaceWith, UInt32 startPos, UInt32 numChars, bool bCaseSensitive, UInt32 numToReplace = -1);	//returns num replaced
	void		Erase(UInt32 startPos, UInt32 numChars);
	std::string	SubString(UInt32 startPos, UInt32 numChars);
	double*		ToFloat(UInt32 startPos, UInt32 numChars);
	char		At(UInt32 charPos);
	static UInt32	GetCharType(char ch);

	std::string String();
	std::tuple<const char*, UInt32>	GetCString();
	UInt32		GetLength();
	UInt32		GetOwningModIndex();
};

enum {
	kCharType_Alphabetic	= 1 << 0,
	kCharType_Digit			= 1 << 1,
	kCharType_Punctuation	= 1 << 2,
	kCharType_Printable		= 1 << 3,
	kCharType_Uppercase		= 1 << 4,
};

class StringVarMap : public VarMap<StringVar>
{
public:
	void Save(OBSESerializationInterface* intfc);
	void Load(OBSESerializationInterface* intfc);
	void Clean();

	UInt32 Add(UInt32 varModIndex, const char* data, bool bTemp = false);
};

extern StringVarMap g_StringMap;

bool AssignToStringVar(COMMAND_ARGS, const char* newValue);

namespace PluginAPI
{
	const char* GetString(UInt32 stringID);
	const char* GetStringWithSize(UInt32 stringID, UInt32* len);
	void SetString(UInt32 stringID, const char* newVal);
	UInt32 CreateString(const char* strVal, void* owningScript);
}
