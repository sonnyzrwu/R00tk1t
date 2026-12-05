#include <Windows.h>
#pragma code_seg(".text")

__declspec(allocate(".text"))
wchar_t kernel32_str[] = L"kernel32.dll";

__declspec(allocate(".text"))
char load_lib_str[] = "LoadLibraryA";

//======================================================================================================
#ifndef __NTDLL_H__
#ifndef TO_LOWERCASE
#define TO_LOWERCASE(out, c1) (out = (c1 <='Z' && c1>= 'A') ? c1 = ((c1 - 'A') + 'a') : c1)
#endif // TO_LOWERCASE
typedef struct _UNICODE_STRING {
	USHORT Length;
	USHORT MaximumLength;
	PWSTR Buffer;
} UNICODE_STRING, * PUNICODE_STRING;


typedef struct _PEB_LDR_DATA {
	ULONG Length;
	BOOLEAN Initialized;
	HANDLE SsHandle;
	LIST_ENTRY InLoadOrderModuleList;
	LIST_ENTRY InMemoryOrderModuleList;
	LIST_ENTRY InInitializationOrderModuleList;
	PVOID EntryInProgress;
} PEB_LDR_DATA, * PPEB_LDR_DATA;

typedef struct _LDR_DATA_TABLE_ENTRY {
	LIST_ENTRY InLoadOrderModuleList;
	LIST_ENTRY InMemoryOrderModuleList;
	LIST_ENTRY InInitializationOrderModuleList;
	void* BaseAddress;
	void* EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STRING FullDllName;
	UNICODE_STRING BaseDllName;
	ULONG Flags;
	SHORT LoadCount;
	SHORT TlsIndex;
	HANDLE SectionHandle;
	ULONG CheckSUm;
	ULONG TimeDateStamp;
} LDR_DATA_TABLE_ENTRY, * PLDR_DATA_TABLE_ENTRY;

typedef struct _PEB
{
	BOOLEAN InheritedAddressSpace;
	BOOLEAN ReadImageFileExecOptions;
	BOOLEAN BeingDebugged;
	BOOLEAN SpareBool;
	HANDLE Mutant;

	PVOID ImageBaseAddress;
	PPEB_LDR_DATA Ldr;
} PEB, * PPEB;

#endif //__NTDLL_H__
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
			if (c1 != c2) {
				break;
			}
		}
		if (module_name[i] == 0 && curr_name[i] == 0) {
			return curr_module->BaseAddress;
		}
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
		DWORD* nameRVA = (DWORD*)((BYTE*)module + functionNamesListRVA + i * sizeof(DWORD));
		WORD* nameIndex = (WORD*)((BYTE*)module + namesOrdinalListRVA + i * sizeof(WORD));
		DWORD* functionRVA = (DWORD*)((BYTE*)module + functionListRVA + (*nameIndex) * sizeof(DWORD));
		CHAR* currentName = (CHAR*)(*nameRVA + (BYTE*)module);

		CHAR* originalFunctionName = func_name; // preserve original array
		while (*func_name && (*func_name == *currentName)) {
			++func_name;
			++currentName;
		}
		if (*func_name != *currentName) {
			func_name = originalFunctionName;
			continue;
		}
		return (BYTE*)module + (*functionRVA);
	}
	return NULL;
}
//======================================================================================================









int main() {
	// Stack based strings for libraries and functions the shellcode needs

    wchar_t kernel32_dll_name[] = { 'k','e','r','n','e','l','3','2','.','d','l','l', 0 };
    char load_lib_name[] = { 'L','o','a','d','L','i','b','r','a','r','y','A',0 };
    char get_proc_name[] = { 'G','e','t','P','r','o','c','A','d','d','r','e','s','s', 0 };
    char user32_dll_name[] = { 'u','s','e','r','3','2','.','d','l','l', 0 };
    char message_box_name[] = { 'M','e','s','s','a','g','e','B','o','x','W', 0 };

    // stack based strings to be passed to the messagebox with win api
    wchar_t msg_content[] = { 'H','e','l','l','o', ' ', 'W','o','r','l','d','!', 0};
    wchar_t msg_title[] = {'D','e','m','o','!',0};


    // resolve kernel32 image base
    LPVOID base = get_module_by_name( (const LPWSTR)kernel32_dll_name );

    if (!base) {
        return 1;
    }

    LPVOID load_lib = get_func_by_name(base, load_lib_name);
    LPVOID get_proc = get_func_by_name(base, get_proc_name);

    if (!load_lib || !get_proc) {
        return 2;
    }

    // _LoadLibraryA is the variable name
    // * Means variable is a pointer
    // WINAPI specifies calling convention
    // HMODULE is the function's return type
    // (LPCSTR lpLibFileName) means the function takes one LPCSTR param
    // (HMODULE (WINAPI*)(LPCSTR)) is the caste on the RH.
    // Interpret load_lib as a ptr to fcn w/ signature:
    //                     HMODULE WINAPI (LPCSTR)
    HMODULE(WINAPI * _LoadLibraryA)(LPCSTR lpLibFileName) = (HMODULE(WINAPI*)(LPCSTR)) load_lib;
    // Next one, get_proc as an exercise, did it myself:
    FARPROC(WINAPI * _GetProcAddress)(HMODULE hModule, LPCSTR lpProcName) = (FARPROC(WINAPI*)(HMODULE, LPCSTR)) get_proc;

    // load user32.dll
    LPVOID u32_dll = _LoadLibraryA(user32_dll_name);


    int(WINAPI * _MessageBoxW)(
        HWND hWnd,
        LPCWSTR lpText,
        LPCWSTR lpCaption,
        UINT uType) = (int(WINAPI*)(HWND, LPCWSTR, LPCWSTR, UINT))  _GetProcAddress((HMODULE)u32_dll, message_box_name);

    if (_MessageBoxW == NULL) return 3;

    _MessageBoxW(0, msg_content, msg_title, MB_OK);

    return 0;
}


/*
AlignRSP PROC
	push rsi ; Preserve RSI since we're stomping on it
	mov rsi, rsp ; Save the value of RSP so it can be restored
	and rsp, 0FFFFFFFFFFFFFFF0h ; Align RSP to 16 bytes
	sub rsp, 020h ; Allocate homing space for ExecutePayload
	call main ; Call the entry point of the payload
	mov rsp, rsi ; Restore the original value of RSP
	pop rsi ; Restore RSI
	ret ; Return to caller
AlignRSP ENDP
*/



