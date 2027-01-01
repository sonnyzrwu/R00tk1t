#include "get_peb.h"






int main() {
	PPEB peb = GetPEB();
	//printf("Fetched the PEB...\n");

	// Replace L"kernel32.dll"
	wchar_t kernel32_dll_name[] = { 'k','e','r','n','e','l','3','2','.','d','l','l', 0 };
	LPVOID kernel32 = GetModuleByName(kernel32_dll_name, peb);

	char getProcAddressStr[] = {'G','e','t','P','r','o','c','A','d','d','r','e','s','s', '\0'};
	LPVOID getProcAddress = GetFunctionByName(kernel32, getProcAddressStr);
	
	/*
	FARPROC GetProcAddress(
		[in] HMODULE hModule,
		[in] LPCSTR  lpProcName);
	*/

	FARPROC (* _GetProcAddress)  (HMODULE hModule, LPCSTR lpProcName) = (FARPROC (*) (HMODULE, LPCSTR)) (getProcAddress);
	
	//LoadLibraryA
	char loadLibraryAStr[] = {'L','o','a','d','L','i','b','r','a','r','y','A', '\0' };
	LPVOID loadLibraryA = GetFunctionByName(kernel32, loadLibraryAStr);	
	//printf("The address of loadLibraryA: 0x%p\n",loadLibraryA);

	/*
	HMODULE LoadLibraryA(
		[in] LPCSTR lpLibFileName
	);
	*/

	HMODULE(*_LoadLibraryA) (LPCSTR lpLibFileName) = (HMODULE(*) (LPCSTR)) loadLibraryA;


	// Replace "user32.dll"
	char user32_dll_name[] = { 'u','s','e','r','3','2','.','d','l','l', 0 };
	HMODULE user32 = _LoadLibraryA(user32_dll_name);

	//printf("The address of user32: 0x%p\n", user32);


	char messageBoxWStr[] = {'M','e','s','s','a','g','e','B','o','x','W', '\0'};

	FARPROC MessageBoxW = _GetProcAddress(user32, messageBoxWStr);
	//printf("The address of %s: 0x%p\n", messageBoxWStr,MessageBoxW);

	/*
	int MessageBoxW(
		[in, optional] HWND    hWnd,
		[in, optional] LPCWSTR lpText,
		[in, optional] LPCWSTR lpCaption,
		[in]           UINT    uType
	);
	*/

	int (* _MessageBoxW ) (HWND hWnd, LPCWSTR lpText, LPCWSTR lpCaption, UINT uType) = (int (*) (HWND, LPCWSTR, LPCWSTR, UINT)) (MessageBoxW);



	// Stack-based strings to be passed to MessageBoxW
	wchar_t msg_content[] = { 'I', ' ', 'd', 'i', 'd', ' ', 'i', 't', '!', 0 };
	wchar_t msg_title[] = { 'H', 'o', 'o', 'r', 'a', 'y', '!', 0 };

	int result = _MessageBoxW(NULL, msg_content, msg_title, MB_OK);
	//printf("The result of MessageBoxW: %d", result);

	return 0;
}

