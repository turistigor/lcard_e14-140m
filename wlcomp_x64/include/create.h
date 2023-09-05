#pragma once

typedef IDaqLDevice* (*CREATEFUNCPTR)(ULONG Slot);

HINSTANCE CallCreateInstance(char* name);

extern CREATEFUNCPTR CreateInstance;