Good day to you and welcome to my little corner of the internet... I kind of like it here, I get to express my ideas and curiosity to make myself into a better cyber security professional. I investigate certain variants of infectious agents and their stealth techniques, and attempt to recreate them here. Some of these aren't inherently malicious so I can't say that any of these are actual rootkits, however, their stealth techniques are present. For every folder you see in this GitHub repository, is a set of programs written in C++ designed to transform those ideas into reality. For every Readme.md file in every folder is a documentation of what I've tried/learned, and further ideas I'd like to explore further... Happy learning









Compile the IAT Rootkit Instructions:
```
//g++ -shared -o evil.dll .\evil.c 

//g++ .\iat_hooking_attempt.c -o .\iat_hooking_attempt

g++ -shared -o evil.dll .\evil.c .\process_injection.c

g++ .\iat_hooking_attempt.c -o .\iat_hooking_attempt .\process_injection.c

```

Compile GDT Hook Rootkit Instructions:
```
1. Ensure when building, to enable MASM.
```
