#include "memory.h"
#include <tlhelp32.h>
#include <psapi.h>

HANDLE Memory::hProcess = nullptr;
DWORD Memory::processId = 0;
uintptr_t Memory::clientBase = 0;
uintptr_t Memory::engineBase = 0;
bool Memory::isInitialized = false;

bool Memory::Initialize() {
    if (isInitialized) return true;
    
    // Найти процесс cs2.exe
    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);
    
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return false;
    
    do {
        if (!_stricmp(entry.szExeFile, "cs2.exe")) {
            processId = entry.th32ProcessID;
            break;
        }
    } while (Process32Next(snapshot, &entry));
    CloseHandle(snapshot);
    
    if (!processId) return false;
    
    hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    if (!hProcess) return false;
    
    // Получить базовые адреса модулей
    clientBase = GetModuleBase("client.dll");
    engineBase = GetModuleBase("engine2.dll");
    
    isInitialized = true;
    return true;
}

uintptr_t Memory::GetModuleBase(const char* moduleName) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processId);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    
    MODULEENTRY32 entry;
    entry.dwSize = sizeof(MODULEENTRY32);
    
    do {
        if (!_stricmp(entry.szModule, moduleName)) {
            CloseHandle(snapshot);
            return (uintptr_t)entry.modBaseAddr;
        }
    } while (Module32Next(snapshot, &entry));
    
    CloseHandle(snapshot);
    return 0;
}

bool Memory::ReadMemory(uintptr_t address, void* buffer, size_t size) {
    if (!isInitialized || !hProcess) return false;
    SIZE_T bytesRead;
    return ReadProcessMemory(hProcess, (LPCVOID)address, buffer, size, &bytesRead) && bytesRead == size;
}

bool Memory::WriteMemory(uintptr_t address, void* buffer, size_t size) {
    if (!isInitialized || !hProcess) return false;
    SIZE_T bytesWritten;
    DWORD oldProtect;
    VirtualProtectEx(hProcess, (LPVOID)address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    bool result = WriteProcessMemory(hProcess, (LPVOID)address, buffer, size, &bytesWritten) && bytesWritten == size;
    VirtualProtectEx(hProcess, (LPVOID)address, size, oldProtect, &oldProtect);
    return result;
}