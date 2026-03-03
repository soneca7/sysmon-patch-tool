#include <SysmonPatchLib.hpp>
#include <iostream>
#include <Windows.h>

using namespace SysmonPatch;

void OnStatusChange(PatchStatus status) {
    std::wcout << L"[STATUS] ";
    switch (status) {
    case PatchStatus::Uninitialized: std::wcout << L"Uninitialized"; break;
    case PatchStatus::Initialized:   std::wcout << L"Initialized";   break;
    case PatchStatus::Patched:       std::wcout << L"Patched";       break;
    case PatchStatus::Restored:      std::wcout << L"Restored";      break;
    case PatchStatus::Error:         std::wcout << L"Error";         break;
    }
    std::wcout << std::endl;
}

void OnError(const std::wstring& error) {
    std::wcout << L"[ERROR] " << error << std::endl;
}

void PrintMenu() {
    std::wcout << L"\n==============================\n";
    std::wcout << L"   SysmonPatch Control Menu\n";
    std::wcout << L"==============================\n";
    std::wcout << L"[1] Ativar Patch\n";
    std::wcout << L"[2] Desativar Patch (Restore)\n";
    std::wcout << L"[0] Sair\n";
    std::wcout << L"> ";
}

int wmain() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Library::SetStatusCallback(OnStatusChange);
    Library::SetErrorCallback(OnError);

    PatchConfig config{};
    config.autoRestore = false;
    config.enableLogging = true;
    Library::SetConfig(config);

    if (!Library::Initialize()) {
        std::wcout << L"Failed to initialize library\n";
        return 1;
    }

    std::wcout << L"Target PID: " << Library::GetTargetPID() << std::endl;

    bool running = true;
    while (running) {
        PrintMenu();

        int option = 0;
        std::wcin >> option;

        switch (option) {

        case 1: { // PATCH
            if (Library::IsPatched()) {
                std::wcout << L"[INFO] Patch já está ativo.\n";
                break;
            }

            std::wcout << L"[+] Aplicando patch...\n";

            PatchResult result = Library::Patch(nullptr);
            if (result != PatchResult::Success) {
                std::wcout << L"[ERROR] Falha ao aplicar patch. Código: "
                    << static_cast<int>(result) << std::endl;
                break;
            }

            while (!Library::IsPatched()) {
                Sleep(50);
            }

            std::wcout << L"[OK] Patch ativado.\n";
            break;
        }

        case 2: { // RESTORE
            if (!Library::IsPatched()) {
                std::wcout << L"[INFO] Patch já está desativado.\n";
                break;
            }

            std::wcout << L"[+] Restaurando...\n";

            PatchResult result = Library::Restore();
            if (result != PatchResult::Success) {
                std::wcout << L"[ERROR] Falha ao restaurar. Código: "
                    << static_cast<int>(result) << std::endl;
                break;
            }

            while (Library::GetStatus() != PatchStatus::Restored) {
                Sleep(50);
            }

            std::wcout << L"[OK] Patch desativado.\n";
            break;
        }

        case 0: // EXIT
            if (Library::IsPatched()) {
                std::wcout << L"[INFO] Restaurando antes de sair...\n";
                Library::Restore();
            }
            running = false;
            break;

        default:
            std::wcout << L"[!] Opção inválida.\n";
            break;
        }
    }

    Library::Shutdown();
    std::wcout << L"\nPrograma finalizado.\n";
    return 0;
}
