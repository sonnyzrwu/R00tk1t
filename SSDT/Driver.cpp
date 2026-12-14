
#include "ssdt.h"
 
DRIVER_UNLOAD DriverUnload;
VOID DriverUnload (
	_In_ _DRIVER_OBJECT *DriverObject
) {
	UNREFERENCED_PARAMETER(DriverObject);
	DbgPrint("[SSDT] Driver unloading. \n");
}


NTSTATUS(NTAPI * originalNtQuerySystemInformation ) (SYSTEM_INFORMATION_CLASS SystemInformationClass, PVOID SystemInformation, ULONG SystemInformationLength, PULONG ReturnLength) = nullptr;

NTSTATUS NtQuerySystemInformationHook(
	            SYSTEM_INFORMATION_CLASS SystemInformationClass,
	       PVOID                    SystemInformation,
	           ULONG                    SystemInformationLength,
	PULONG                   ReturnLength
) {
	DbgPrint("We have called the hook function! Mawhaha \n");

	return originalNtQuerySystemInformation(SystemInformationClass, SystemInformation, SystemInformationLength, ReturnLength);
}


 
extern "C" void disableWP_CR0();
extern "C" void enableWP_CR0();
extern "C"
NTSTATUS DriverEntry( 
	_In_ PDRIVER_OBJECT DriverObject,
	_In_ PUNICODE_STRING RegistryPath
) {

	
	UNREFERENCED_PARAMETER(RegistryPath);

	DriverObject->DriverUnload = DriverUnload;
	PVOID KeAddSystemServiceTableAddress = GetKeAddSystemServiceTableAddress();

	SYSTEM_SERVICE_TABLE * SystemServiceTable = (SYSTEM_SERVICE_TABLE *) GetSSDT( KeAddSystemServiceTableAddress);
	DbgPrint("KeServiceDescriptorTable ServiceTable  %p \r\n", SystemServiceTable->KiServiceTable);
	DbgPrint("KeServiceDescriptorTable Count         %p \r\n", SystemServiceTable->CounterBaseTable);
	DbgPrint("KeServiceDescriptorTable Limit         %llu \r\n", SystemServiceTable->nSystemCalls);
	DbgPrint("KeServiceDescriptorTable ArgumentTable %p \r\n", SystemServiceTable->KiArgumentTable);
	

	
	// Get address of NtCreateFile or NtQuerySystemInformation
	UNICODE_STRING targetRoutine;
	//RtlInitUnicodeString(&targetRoutine, L"NtCreateFile");
	RtlInitUnicodeString(&targetRoutine, L"NtQuerySystemInformation");
	PVOID addressTargetRoutine = MmGetSystemRoutineAddress(&targetRoutine);
	originalNtQuerySystemInformation = (NTSTATUS (NTAPI *) (SYSTEM_INFORMATION_CLASS, PVOID, ULONG, PULONG) ) addressTargetRoutine;
	DbgPrint("NtQuerySystemInformation: %p\n", addressTargetRoutine);




	// Walk SSDT
	PULONG table = (PULONG) (*SystemServiceTable).KiServiceTable;

	ULONG_PTR base = (ULONG_PTR)table;

	ULONG  * targetIndex = nullptr;
	LONG targetOffset;

	for (ULONG i = 0; i < (ULONG) SystemServiceTable->nSystemCalls; i++) {
		ULONG entry = table[i];
		LONG offset = ((LONG)entry >> 4); // LONG entry =  (LONG) (offset << 4)
		ULONG_PTR address = base + offset; /// offset = ((ULONG_PTR) address) - base

		DbgPrint("SSDT[%lu]: Address: %p\n", i, (PVOID) address);

		if (address == (ULONG_PTR)addressTargetRoutine) {
			*targetIndex = i; // Save the target index
			targetOffset = offset;
			DbgPrint("We found the index of NtQuerySystemInformation: %lu", *targetIndex);
			break;
		}
	}

	/*
	0: kd> g
	KeServiceDescriptorTable ServiceTable  FFFFF803E54DADC0 
	KeServiceDescriptorTable Count         0000000000000000 
	KeServiceDescriptorTable Limit         00000000000001e9 
	KeServiceDescriptorTable ArgumentTable FFFFF803E54DB568 
	Break instruction exception - code 80000003 (first chance)

	0: kd> dq nt!KeServiceDescriptorTable L4
	fffff803`e66018c0  fffff803`e54dadc0 00000000`00000000
	fffff803`e66018d0  00000000`000001e9 fffff803`e54db568
	*/
	disableWP_CR0();

	// Now we can actually hook... Preparing to bluescreen :(

	ULONG_PTR NtQuerySystemInformationHookAddress = (ULONG_PTR)NtQuerySystemInformationHook;

	ULONG_PTR offsetHook = NtQuerySystemInformationHookAddress - base; // obtain offset

	LONG entry = (LONG)(offsetHook << 4);
	DbgPrint("Before installing the hook :P\n");


	table[*targetIndex] = entry; // Installed the hook
	DbgPrint("Installed the hook\n");

	/*
	ULONG_PTR offset = address - base;
	LONG entry = (LONG)(offset << 4);
	*/








	enableWP_CR0();
	
	return STATUS_SUCCESS;
}
