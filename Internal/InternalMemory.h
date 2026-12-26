#pragma once
#include <Windows.h>
#include <cstdio>
#include <cstdint>

typedef void* (__stdcall* fn_CPU)(void* pVM, int cpuID);
typedef int(__stdcall* fn_InternalRead)(void* pVM, uintptr_t address, void* buffer, size_t size);
typedef int(__stdcall* fn_InternalWrite)(void* pVM, uintptr_t address, void* buffer, size_t size);
typedef int(__stdcall* fn_cast)(void* pVCpu, uintptr_t address, uintptr_t* phyAddress);

inline fn_CPU pCPU = nullptr;
inline fn_InternalRead pRead = nullptr;
inline fn_InternalWrite pWrite = nullptr;
inline fn_cast pCast = nullptr;

namespace Mem {
	
	inline void* cpu = nullptr;
	inline void* vm = nullptr;

	inline bool Init(void* pVM) {
		
		vm = pVM;
		HMODULE Dll = GetModuleHandleA("ROY.dll");

		if (!Dll) {
			printf("ROY.dll not found!\n");
			return false;
		}

		pCPU = (fn_CPU)GetProcAddress(Dll, "CPU");
		pRead = (fn_InternalRead)GetProcAddress(Dll, "InternalRead");
		pWrite = (fn_InternalWrite)GetProcAddress(Dll, "InternalWrite");
		pCast = (fn_cast)GetProcAddress(Dll, "Cast");

		if (!pCPU || !pRead || !pWrite || !pCast) {
			printf("Failed to get function addresses from ROY.dll!\n");
			return false;
		}

		int core = 0; // Assuming core 0 for simplicity

		cpu = pCPU(vm, core);
		if (!cpu) {
			printf("Failed to get CPU instance!\n");
			return false;
		}
		return true;

	}


	inline bool Translate(uint64_t virtualAddr, uint64_t& physicalAddr) {
		physicalAddr = 0;
		uintptr_t phys = 0;
		int status = pCast(cpu, (uintptr_t)virtualAddr, &phys);
		if (status != 0 || phys == 0) {
			return false;
		}
		physicalAddr = (uint64_t)phys;
		return true;
	}

	template<typename T>
	inline bool Write(uint64_t Addr, T value) {
		uint64_t phys;
		if (!Translate(Addr, phys)) {
			return false;
		}
		int status = pWrite(vm, (uintptr_t)phys, &value, sizeof(T));
		return(status == 0);
	}

	template<typename T>
	inline bool Read(uint64_t Addr, T& out) {
		uint64_t phys;
		if (!Translate(Addr, phys)) {
			return false;
		}
		int status = pRead(vm, (uintptr_t)phys, &out, sizeof(T));
		return(status == 0);
	}


}


