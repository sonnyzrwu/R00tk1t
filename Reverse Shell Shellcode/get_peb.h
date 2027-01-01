#include "peb.h"

int custom_wcscmp(const wchar_t* s1, const wchar_t* s2) {
	while (*s1 && (*s1 == *s2)) {
		s1++;
		s2++;
	}
	return *(const unsigned short*)s1 - *(const unsigned short*)s2;
}

void* custom_memset(void* dest, int value, size_t count) {
	unsigned char* ptr = (unsigned char*)dest;
	unsigned char byte_val = (unsigned char)value;

	while (count > 0) {
		*ptr = byte_val;
		ptr++;
		count--;
	}

	return dest;
}


PPEB GetPEB() {
	PPEB peb = NULL;
#if defined(_WIN64)
	peb = (PPEB) __readgsqword(0x60); // Get teb, move 60 bytes to obtain peb
#else
	peb = (PPEB)__readfsdword(0x30); // for 32 bit
#endif
	return peb;
}


LPVOID GetModuleByName( WCHAR * moduleName, PPEB peb) {
	PPEB_LDR_DATA ldr = peb->Ldr;
	LIST_ENTRY list = ldr->InLoadOrderModuleList;
	LIST_ENTRY * Flink = list.Flink;
	PLDR_DATA_TABLE_ENTRY pldrDTE = (PLDR_DATA_TABLE_ENTRY )( Flink );
	PLDR_DATA_TABLE_ENTRY currentModule = pldrDTE;
	// Do first strcmp
	WCHAR * currentName = (WCHAR *)currentModule->BaseDllName.Buffer;
	int status = custom_wcscmp(currentName, moduleName);
	if (status == 0) {
		return (LPVOID)currentModule;
	}
	currentModule = (PLDR_DATA_TABLE_ENTRY)currentModule->InLoadOrderModuleList.Flink; // Update next
	//printf("The first module is: %ls\n", currentName);
	// Then loop through the rest
	while (currentModule != pldrDTE) {
		//printf("The current module is: %ls\n", currentName);
		currentName = (WCHAR *)(currentModule->BaseDllName.Buffer);
		int i;
		for (i = 0; currentName[i] != 0 && moduleName[i] != 0; ++i) { // do a strcmp
			WCHAR c1, c2;
			TO_LOWERCASE(c1, currentName[i]);
			TO_LOWERCASE(c2, moduleName[i]);
			if (c1 != c2) {
				break;
			}
		}
		// If you make the entire loop and both reach null terminate char, you have the module.
		if (currentName[i] == 0 && moduleName[i] == 0) {
			//printf("We found kernel32.dll\n");
			return currentModule->BaseAddress;
		}
		currentModule = (PLDR_DATA_TABLE_ENTRY) currentModule->InLoadOrderModuleList.Flink;
	}
	//printf("Could not find kernel32.dll :(");
	return NULL;
}



LPVOID GetFunctionByName(LPVOID moduleBaseAddress, CHAR * functionName) {
	IMAGE_DOS_HEADER* idh = (IMAGE_DOS_HEADER*)moduleBaseAddress;
	
	IMAGE_NT_HEADERS64* inth = (IMAGE_NT_HEADERS64 *) (idh->e_lfanew + (BYTE*)moduleBaseAddress);

	IMAGE_DATA_DIRECTORY exportDirectory = inth->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];

	if (exportDirectory.VirtualAddress == NULL) {
		return NULL;
	}

	DWORD exportDirectoryVirtualAddress = exportDirectory.VirtualAddress;

	IMAGE_EXPORT_DIRECTORY*  exportDescriptor = (IMAGE_EXPORT_DIRECTORY *)((DWORD_PTR)moduleBaseAddress + exportDirectoryVirtualAddress);

	DWORD addressOfFunctions = exportDescriptor->AddressOfFunctions;
	DWORD addressOfNameOrdinals = exportDescriptor->AddressOfNameOrdinals;
	DWORD addressOfNames = exportDescriptor->AddressOfNames;


	SIZE_T namesCount = exportDescriptor->NumberOfFunctions;

	for (SIZE_T i = 0; i < namesCount; ++i) {
		DWORD * addressOfFunctionsRVAi = (DWORD *)((DWORD_PTR) moduleBaseAddress + addressOfFunctions + (i * sizeof(DWORD)));
		DWORD * addressOfNamesRVAi = (DWORD*)((DWORD_PTR)moduleBaseAddress + addressOfNames + (i * sizeof(DWORD)));
		CHAR * name = (CHAR*)(*addressOfNamesRVAi + (DWORD_PTR)moduleBaseAddress);

		//printf("[%u] %s\n", i, name);

		//printf("I hope this is the right track... %s, Address: 0x%p\n", name, (void*)(*addressOfFunctionsRVAi + (DWORD_PTR)moduleBaseAddress));
		int j;
		for ( j = 0; name[j] != 0 && functionName[j] != 0; ++j) {
			//CHAR c1, c2;
			// Beware Char with WCHAR... BEWARE BEWARE BEWARE
			//printf("strcmp...");
			

			if (name[j] != functionName[j]) {
				break;
			}
		}

		if (name[j] == 0 && functionName[j] == 0) { 
			//printf("Look what we got! %s, Address: 0x%p", name,(void *) (*addressOfFunctionsRVAi + (DWORD_PTR) moduleBaseAddress ));
			return (LPVOID) (*addressOfFunctionsRVAi + (DWORD_PTR) moduleBaseAddress);
		}
		j = 0;


	}

	//printf("Unable to find %s :(\n", functionName);

	return NULL;
}



