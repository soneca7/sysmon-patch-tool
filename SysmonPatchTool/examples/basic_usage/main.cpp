#include <SysmonPatchLib.hpp>
#include <iostream>
#include <Windows.h>

using namespace SysmonPatch;

int main() {
    std::wcout << L"=== SysmonPatchLib - Basic Usage Example ===" << std::endl;

    std::wcout << L"Initializing..." << std::endl;
    if (!Library::Initialize()) {
        std::wcout << L"ERROR: " << Library::GetLastError() << std::endl;
        return 1;
    }

    std::wcout << L"Initialized successfully!" << std::endl;
    std::wcout << L"Target PID: " << Library::GetTargetPID() << std::endl;

    std::wcout << L"Applying patch..." << std::endl;
    auto result = Library::Patch([]() {
        std::wcout << L"[CALLBACK] Patch applied successfully!" << std::endl;
        });

    if (result == PatchResult::Success) {
        std::wcout << L"Patch request sent. Waiting for confirmation..." << std::endl;

        Sleep(60000);

        std::wcout << L"Restoring..." << std::endl;
        Library::Restore();

        Sleep(35000);
    }
    else {
        std::wcout << L"Failed to patch: " << static_cast<int>(result) << std::endl;
    }

    Library::Shutdown();
    std::wcout << L"Shutdown complete." << std::endl;

    return 0;
}