Update: 2026-12-13
We have found NtQuerySystemInformation. The intent is to eventually conceal a process by hooking this API.
As expected, we blue screened. 
```
KeServiceDescriptorTable ServiceTable  FFFFF80590CDADC0 
KeServiceDescriptorTable Count         0000000000000000 
KeServiceDescriptorTable Limit         489 
KeServiceDescriptorTable ArgumentTable FFFFF80590CDB568 
NtQuerySystemInformation: FFFFF80591606D20
SSDT[0]: Address: FFFFF80590F9D590
SSDT[1]: Address: FFFFF80591075400
SSDT[2]: Address: FFFFF8059163BC50
SSDT[3]: Address: FFFFF805914094A0
SSDT[4]: Address: FFFFF80591471270
SSDT[5]: Address: FFFFF805912AF450
SSDT[6]: Address: FFFFF805914708A0
SSDT[7]: Address: FFFFF805914E96E0
SSDT[8]: Address: FFFFF805914E8F50
SSDT[9]: Address: FFFFF80591595870
SSDT[10]: Address: FFFFF805915C09F0
SSDT[11]: Address: FFFFF805914B1740
SSDT[12]: Address: FFFFF8059160E440
SSDT[13]: Address: FFFFF805915361B0
SSDT[14]: Address: FFFFF80591595510
SSDT[15]: Address: FFFFF80591470F10
SSDT[16]: Address: FFFFF805914C34D0
SSDT[17]: Address: FFFFF805914C9DA0
SSDT[18]: Address: FFFFF8059164DD70
SSDT[19]: Address: FFFFF8059144B990
SSDT[20]: Address: FFFFF8059158D390
SSDT[21]: Address: FFFFF80591511AD0
SSDT[22]: Address: FFFFF8059146FC80
SSDT[23]: Address: FFFFF8059144A840
SSDT[24]: Address: FFFFF80591504F90
SSDT[25]: Address: FFFFF805915BB2E0
SSDT[26]: Address: FFFFF805915C0890
SSDT[27]: Address: FFFFF805916C82B0
SSDT[28]: Address: FFFFF805915329B0
SSDT[29]: Address: FFFFF8059167DF60
SSDT[30]: Address: FFFFF805915766C0
SSDT[31]: Address: FFFFF80591523BD0
SSDT[32]: Address: FFFFF805915A10C0
SSDT[33]: Address: FFFFF805916E6040
SSDT[34]: Address: FFFFF8059155EFB0
SSDT[35]: Address: FFFFF8059149C8D0
SSDT[36]: Address: FFFFF8059147BAA0
SSDT[37]: Address: FFFFF805915399F0
SSDT[38]: Address: FFFFF8059147A9D0
SSDT[39]: Address: FFFFF80590FAB2D0
SSDT[40]: Address: FFFFF805914B4E00
SSDT[41]: Address: FFFFF80591623660
SSDT[42]: Address: FFFFF805914AAB00
SSDT[43]: Address: FFFFF805914B1760
SSDT[44]: Address: FFFFF805915B4090
SSDT[45]: Address: FFFFF805916B3E50
SSDT[46]: Address: FFFFF805916DEDF0
SSDT[47]: Address: FFFFF8059147BAC0
SSDT[48]: Address: FFFFF8059147A880
SSDT[49]: Address: FFFFF8059160DB80
SSDT[50]: Address: FFFFF80591449DB0
SSDT[51]: Address: FFFFF805914C78C0
SSDT[52]: Address: FFFFF805914B6600
SSDT[53]: Address: FFFFF805914ECC90
SSDT[54]: Address: FFFFF80591606D20
```

Update: 2026-10-29
Detonated on Windows 10 and Windows 11 victim machines, blue screened.

Stop Code: SYSTEM THREAD EXCEPTION NOT HANDLED (0x7E)

Tricky part is finding the SSDT itself. 32 bit OS exports such objects.
64 bit doesn't. 

Next courses of action: Either find another way to look for SSDT, or debug FindSSDT(). Another option is to simply set a breakpoint at load, and then step through to find the cause. Option 3 is to downgrade to an even dumber version of Windows, or make it 32 bit so you can simply read the exported SSDT from the kernel.

This guy actually managed to defeat PatchGuard!!!
https://github.com/0xflux/Hells-Hollow/blob/master/readme.md
https://fluxsec.red/hells-hollow-a-new-SSDT-hooking-technique-with-alt-syscalls-rootkit


Update: 2026-11-07, We found the SSDT!
```
0: kd> dq nt!KeServiceDescriptorTable L4
fffff803`e66018c0  fffff803`e54dadc0 00000000`00000000
fffff803`e66018d0  00000000`000001e9 fffff803`e54db568
0: kd> g
KeServiceDescriptorTable ServiceTable  FFFFF803E54DADC0 
KeServiceDescriptorTable Count         0000000000000000 
KeServiceDescriptorTable Limit         00000000000001e9 
KeServiceDescriptorTable ArgumentTable FFFFF803E54DB568 
Break instruction exception - code 80000003 (first chance)
```

Update: 2026-11-08

Obtained the error:


>sc start [NAMEOFFILE] [SC] StartService FAILED 577: Windows cannot verify the digital signature for this file. A recent hardware or software change might have installed a file that is signed incorrectly or damaged, or that might be malicious software from an unknown source.

FIND ANOTHER WAY TO DETONATE


