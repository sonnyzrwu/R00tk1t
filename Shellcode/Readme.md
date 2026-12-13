```
================================================== UPDATE 13-12-2026 ==================================================
We discover some design features that are problematic for this project.
The original intent is to create Keylogger shellcode to be injected into a legitimate process via conventional process
injection. We discover that due to SetWindowsHookEx, the API expects a very specific function pointer that points to a
function that has a very specific function signature. The pointed function requires API calls that cannot be passed as 
a parameter as that would ruin the function signature. We tried a function wrapper, to discover that you will repopulate
the global address table upon every key stroke (computationally inefficient). 

To further continue this project, we need to find a way to initialize a global ADDRESS_TABLE once for all functions to
access, without utilizing a global variable that will be stashed into .DATA section. 

=======================================================================================================================
```

In this project, we investigate the creation of shellcode. By definition, shellcode should be entirely self sufficient to the point where you can inject into any benign process and the shellcode will run. No dependencies. 

Whilst attempting to create shellcode, we had a get-cpp.h and get-cpp.cpp, coupled with shellcode.cpp.
The actual instructions didn't have get-cpp.* separated, it all had its code in the get-cpp.h. I had some trouble compiling and linking after some
"unreferenced object" errors, I knew it was possible to construct shellcode this manner however I eventually scraped my idea and simply followed the tutorial.

Note: Most of this is indeed from reading Red Team's notes, and some other textbooks: 
```
https://www.ired.team/offensive-security/code-injection-process-injection/writing-and-compiling-shellcode-in-c#peb-lookup.h
```
Let's track what we did.
We first cut and pasted all the contents into shellcode.cpp, and scraped the idea of "#include 'get-peb.h'".
We can now compile utilizing the follow instructions:
1. Make sure you're using the right architecture. Yes, that means you.
```
cl.exe /c /FA /GS- shellcode.cpp
```
/c - Compile without linking

/FA - Generate an assembly listing

/GS - Disable security cookie

This should produce shellcode.asm.


2.
Getting rid of XDATA and PDATA (we don't need exception handling here :P), fixing gs:96 into gs:[96], and removing LIBC and OLDNAMES and utilizing AlignRSP in .TEXT section, we can now finally run this command:
```
ml64.exe "shellcode.asm" /link /entry:AlignRSP
```

Congrats! Now you can verify your successfully created shellcode by pasting the .text section in a x64dbg session with Notepad.exe running. Follow the steps below on how to verify the functionality of your shellcode - you should see a Message Box appear.





We were able to verify that the shellcode was successfully compiled when we used CFF Explorer to carve the bytes out, paste them into x64dbg.exe, modifying the RIP pointer to point at the appropriate instruction, that a Message Box pops up.

The steps are as follows:
1. In CFF Explorer, find the raw address of the .text section (the physical address, not the virtual address).
  This address tells you where exactly it is stored on disk. Coupled with the Virtual size (I think it was 0x7E7) you can highlight the exact hex and copy it.
2. In x64dbg, open notepad.exe. In the dump below, paste your payload (whilst ignoring size), and modify your RIP to point at where the payload is pasted.
3. Set your breakpoint during the 'call' instruction in the stack alignment procedure
```
AlignRSP PROC
	push rsi ; Preserve RSI since we're stomping on it
	mov rsi, rsp ; Save the value of RSP so it can be restored
	and rsp, 0FFFFFFFFFFFFFFF0h ; Align RSP to 16 bytes
	sub rsp, 020h ; Allocate homing space for ExecutePayload
	call main ; Call the entry point of the payload <----------------------------Set breakpoint here!
	mov rsp, rsi ; Restore the original value of RSP
	pop rsi ; Restore RSI
	ret ; Return to caller
AlignRSP ENDP
```
4. Watch your Message Box appear.

Future ideas:
Implement Elliptic Curve Cryptography using P-256 and manually obfuscate the living daylights out of your shellcode to evade antivirus.
Actually create a live payload that enables a back door.
   
