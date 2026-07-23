#pragma once
#include <windows.h>
#include <cstdint>
#include <vector>

class Memory {
public:
    static bool Initialize();
    static void Cleanup();
    
    static bool ReadMemory(uintptr_t address, void* buffer, size_t size);
    static bool WriteMemory(uintptr_t address, void* buffer, size_t size);
    
    template<typename T>
    static bool Read(uintptr_t address, T& out) {
        return ReadMemory(address, &out, sizeof(T));
    }
    
    template<typename T>
    static bool Write(uintptr_t address, T value) {
        return WriteMemory(address, &value, sizeof(T));
    }
    
    static uintptr_t GetClientBase();
    static uintptr_t GetEngineBase();
    static uintptr_t GetModuleBase(const char* moduleName);
    static uintptr_t PatternScan(const char* module, const char* pattern);
    
    static HANDLE GetProcessHandle() { return hProcess; }
    static DWORD GetProcessId() { return processId; }
    
private:
    static HANDLE hProcess;
    static DWORD processId;
    static uintptr_t clientBase;
    static uintptr_t engineBase;
    static bool isInitialized;
};