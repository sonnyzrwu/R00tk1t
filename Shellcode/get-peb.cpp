#include "get-peb.h"

/* =================================INLINE==============================
In modern C++, the term inline has evolved to mean “multiple definitions are allowed”. Thus, an inline function is one that is allowed to be defined in multiple translation units (without violating the ODR). The linker will deduplicate. For every definition for an inline function must be identical, otherwise undefined behaviour will be the result
*/


/*
We have:
GS->TEB---[0x30]--->PEB---->_PEB_LDR_DATA----> InMemoryOrderModuleList
kd>dt _PEB_LDR_DATA
ntdll !_PEB_LDR_DATA
	Length
	Initialized
	SsHandle
	InLoadOrderModuleList
	InMemoryOrderModuleList: _LIST_ENTRY
*/


/*
get_module_by_name takes in a string like object denoted module_name,
and traverses InMemoryOrderModuleList (LIST_ENTRY type embedded inside 
a larget Data Type "LDR_DATA_TABLE_ENTRY") 
*/
inline LPVOID get_module_by_name(WCHAR* module_name) {
	PPEB peb = NULL;
#if defined(_WIN64)
	peb = (PPEB)__readgsqword(0x60); // Get the TEB in GS, move 60 bytes to obtain PEB.
#else
	peb = (PPEB)__readfsdword(0x30);
#endif
	PPEB_LDR_DATA ldr = peb->Ldr;
	LIST_ENTRY list = ldr->InLoadOrderModuleList;

	PLDR_DATA_TABLE_ENTRY Flink = *((PLDR_DATA_TABLE_ENTRY*)(&list));
	PLDR_DATA_TABLE_ENTRY curr_module = Flink;

	while (curr_module != NULL && curr_module->BaseAddress != NULL) {
		if (curr_module->BaseDllName.Buffer == NULL) continue;
		WCHAR* curr_name = curr_module->BaseDllName.Buffer;

		size_t i = 0;

		// perform a strcmp.
		for (i = 0; module_name[i] != 0 && curr_name[i] != 0; i++) {
			WCHAR c1, c2;
			TO_LOWERCASE(c1, module_name[i]);
			TO_LOWERCASE(c2, curr_name[i]);
			// You can also do strcmp instead of if (c1 != c2)
			if (c1 != c2) { 
				break;
			}
		}
		if (module_name[i] == 0 && curr_name[i] == 0) {
			// Both arrays have reached NULL character
			// We have found the module name.
			return curr_module->BaseAddress;
		}
		// Not the right module, next please.
		// Flink points to the next element.
		curr_module = (PLDR_DATA_TABLE_ENTRY)curr_module->InLoadOrderModuleList.Flink;
	}
	return NULL;
}

inline LPVOID get_func_by_name(LPVOID module, char* func_name) {

	IMAGE_DOS_HEADER* idh = (IMAGE_DOS_HEADER*)module;

	if (idh->e_magic != IMAGE_DOS_SIGNATURE) {
		return NULL;
	}

	IMAGE_NT_HEADERS64* ntHeaders = (IMAGE_NT_HEADERS64*)((BYTE*)module + idh->e_lfanew);


	IMAGE_DATA_DIRECTORY exportDirectory = ntHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];

	if (exportDirectory.VirtualAddress == NULL) {
		return NULL;
	}

	DWORD exportAddress = exportDirectory.VirtualAddress;

	IMAGE_EXPORT_DIRECTORY* exportDescriptor = (IMAGE_EXPORT_DIRECTORY*)(exportAddress + (DWORD_PTR)module);

	DWORD functionListRVA = exportDescriptor->AddressOfFunctions;
	DWORD functionNamesListRVA = exportDescriptor->AddressOfNames;
	DWORD namesOrdinalListRVA = exportDescriptor->AddressOfNameOrdinals;

	SIZE_T namesCount = exportDescriptor->NumberOfNames;

	for (SIZE_T i = 0; i < namesCount; ++i) {
		// A DWORD like functionNamesListRVA, added to BYTE * (module) advances the pointer by the number of bytes represented by that DWORD.

		DWORD* nameRVA = (DWORD*)((BYTE*)module + functionNamesListRVA + i * sizeof(DWORD));
		WORD* nameIndex = (WORD*)((BYTE*)module + namesOrdinalListRVA + i * sizeof(WORD));
		DWORD* functionRVA = (DWORD*)((BYTE*)module + functionListRVA + (*nameIndex) * sizeof(DWORD));

		// nameRVA = (BYTE *)module + finctionNamesListRVA[i]
		// nameRVA points to another offset memory address.
		// Add that offset with (BYTE *) module
		CHAR* currentName = (CHAR*)(*nameRVA + (BYTE*)module);

		//size_t k = 0;
		//for (k = 0; func_name[k] != 0 && currentName[i] != 0; ++k) {
		//	if (func_name[k] != currentName[k]) break;
		//}
		///* Remark: This is called array subscripting, func_name[k] <==> *(func_name + k) */
		//if (func_name[k] == 0 && currentName[k]) {
		//	return (BYTE*)module + (*functionRVA);
		//}

		if (strcmp(func_name, currentName)) {
			return ((BYTE*)module + (*functionRVA));
		}
	}

	
	return NULL;
}













