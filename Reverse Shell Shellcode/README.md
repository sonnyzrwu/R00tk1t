

```
===============================================UPDATE-2027-01-01===============================================

ml64.exe main.asm /link /entry:AlignRSP
Microsoft (R) Macro Assembler (x64) Version 14.51.36260.0
Copyright (C) Microsoft Corporation.  All rights reserved.

 Assembling: main.asm
main.asm(59) : error A2006:undefined symbol : FLAT

When encountering this error, simply Ctrl+H and replace all instances of "OFFSET FLAT:" with simply nothing.
But this is also an indicator you f-ed up and have strings living in rdata. Everything needs to live on the stack, yes that means you.
```

Currently this is a simple message box. Will eventually replace this with actual malicious stuff, DO NOT TOUCH.



