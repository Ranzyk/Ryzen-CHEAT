#include <windows.h>
#include <d3d9.h>
#include "cheat.h"
#include "menu.h"

IDirect3DDevice9* pDevice = nullptr;
Cheat* g_Cheat = nullptr;
HWND g_Hwnd = nullptr;
bool g_Running = true;

// Hook для EndScene
typedef HRESULT(__stdcall* EndScene_t)(IDirect3DDevice9*);
EndScene_t oEndScene = nullptr;

HRESULT __stdcall hkEndScene(IDirect3DDevice9* device) {
    if (!pDevice) pDevice = device;
    if (!g_Cheat) return oEndScene(device);
    
    g_Cheat->Run();
    Menu::Render(g_Cheat);
    
    return oEndScene(device);
}

// Получение VTable для хука
void HookD3D9(IDirect3DDevice9* device) {
    void** vtable = *(void***)device;
    
    // Сохраняем оригинал EndScene (индекс 42)
    oEndScene = (EndScene_t)vtable[42];
    
    // Заменяем
    DWORD oldProtect;
    VirtualProtect(&vtable[42], sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProtect);
    vtable[42] = hkEndScene;
    VirtualProtect(&vtable[42], sizeof(void*), oldProtect, &oldProtect);
}

DWORD WINAPI MainThread(LPVOID param) {
    AllocConsole();
    freopen("CONOUT$", "w", stdout);
    freopen("CONIN$", "r", stdin);
    
    printf("[Ryzen] Initializing...\n");
    
    g_Hwnd = FindWindowA(nullptr, "Counter-Strike 2");
    if (!g_Hwnd) {
        printf("[Ryzen] CS2 not found!\n");
        return 1;
    }
    
    g_Cheat = new Cheat();
    if (!g_Cheat->IsInitialized()) {
        printf("[Ryzen] Failed to initialize cheat!\n");
        return 1;
    }
    
    // Получаем D3D9 устройство через оконную процедуру
    IDirect3DDevice9* device = nullptr;
    D3DPRESENT_PARAMETERS params = {0};
    params.Windowed = TRUE;
    params.SwapEffect = D3DSWAPEFFECT_DISCARD;
    params.hDeviceWindow = g_Hwnd;
    
    IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) {
        printf("[Ryzen] Failed to create D3D9!\n");
        return 1;
    }
    
    if (FAILED(d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, g_Hwnd,
                                  D3DCREATE_SOFTWARE_VERTEXPROCESSING, &params, &device))) {
        printf("[Ryzen] Failed to create D3D9 device!\n");
        return 1;
    }
    
    HookD3D9(device);
    Menu::Initialize(g_Hwnd, device);
    
    printf("[Ryzen] Cheat loaded! Press INS to toggle menu.\n");
    
    // Основной цикл
    MSG msg;
    while (g_Running) {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        
        if (GetAsyncKeyState(VK_INSERT) & 1) {
            Menu::Toggle();
        }
        
        if (GetAsyncKeyState(VK_END) & 1) {
            g_Running = false;
        }
        
        Sleep(10);
    }
    
    // Cleanup
    Menu::Shutdown();
    delete g_Cheat;
    FreeConsole();
    FreeLibraryAndExitThread((HMODULE)param, 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, MainThread, hModule, 0, nullptr);
    }
    return TRUE;
}