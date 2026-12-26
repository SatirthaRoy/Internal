// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "Data.h"
#include "InternalMemory.h"



extern "C" __declspec(dllexport) void __stdcall Load(void* pVM)
{
	// Load the DLL

	AllocConsole();
	freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
	
    if (pVM == nullptr) {
        return;
    }

	if (!Mem::Init(pVM)) {
		return;
	}

	data::Work();

}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    
	    DisableThreadLibraryCalls(hModule);
        break;


    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

