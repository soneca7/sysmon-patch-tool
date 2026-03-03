#include "../../include/SysmonPatchLib.hpp"
#include "../core/SysmonPatchTool.hpp"
#include <memory>
#include <mutex>

namespace SysmonPatch {

    class LibraryImpl {
    public:
        std::unique_ptr<SysmonPatchTool> tool;
        PatchConfig config;
        StatusCallback statusCallback;
        ErrorCallback errorCallback;
        std::wstring lastError;
        std::mutex mutex;

        LibraryImpl() : tool(std::make_unique<SysmonPatchTool>()) {}

        void NotifyStatus(PatchStatus status) {
            if (statusCallback) {
                statusCallback(status);
            }
        }

        void NotifyError(const std::wstring& error) {
            std::lock_guard<std::mutex> lock(mutex);
            lastError = error;
            if (errorCallback) {
                errorCallback(error);
            }
        }
    };

    static std::unique_ptr<LibraryImpl> g_impl;
    static std::mutex g_initMutex;

    bool Library::Initialize() {
        std::lock_guard<std::mutex> lock(g_initMutex);

        if (!g_impl) {
            g_impl = std::make_unique<LibraryImpl>();
        }

        if (g_impl->tool->Initialize()) {
            g_impl->NotifyStatus(PatchStatus::Initialized);
            return true;
        }

        g_impl->NotifyError(L"Failed to initialize SysmonPatchTool");
        return false;
    }

    bool Library::IsInitialized() {
        std::lock_guard<std::mutex> lock(g_initMutex);
        return g_impl && g_impl->tool->IsInitialized();
    }

    void Library::Shutdown() {
        std::lock_guard<std::mutex> lock(g_initMutex);

        if (g_impl) {
            if (g_impl->tool->IsPatched()) {
                g_impl->tool->Restore();
            }
            g_impl.reset();
        }
    }

    PatchResult Library::Patch(PatchCallback callback) {
        if (!IsInitialized()) {
            return PatchResult::NotInitialized;
        }

        if (g_impl->tool->IsPatched()) {
            return PatchResult::AlreadyPatched;
        }

        auto wrappedCallback = [callback]() {
            if (callback) {
                callback();
            }
            if (g_impl) {
                g_impl->NotifyStatus(PatchStatus::Patched);
            }
            };

        if (g_impl->tool->Patch(wrappedCallback)) {
            return PatchResult::Success;
        }

        g_impl->NotifyError(L"Failed to apply patch");
        return PatchResult::MemoryError;
    }

    bool Library::IsPatched() {
        return g_impl && g_impl->tool->IsPatched();
    }

    PatchResult Library::Restore() {
        if (!IsInitialized()) {
            return PatchResult::NotInitialized;
        }

        if (g_impl->tool->Restore()) {
            g_impl->NotifyStatus(PatchStatus::Restored);
            return PatchResult::Success;
        }

        return PatchResult::UnknownError;
    }

    void Library::SetConfig(const PatchConfig& config) {
        if (g_impl) {
            std::lock_guard<std::mutex> lock(g_impl->mutex);
            g_impl->config = config;
        }
    }

    PatchConfig Library::GetConfig() {
        if (g_impl) {
            std::lock_guard<std::mutex> lock(g_impl->mutex);
            return g_impl->config;
        }
        return PatchConfig{};
    }

    PatchStatus Library::GetStatus() {
        if (!g_impl) return PatchStatus::Uninitialized;
        if (!g_impl->tool->IsInitialized()) return PatchStatus::Initialized;
        if (g_impl->tool->IsPatched()) return PatchStatus::Patched;
        return PatchStatus::Restored;
    }

    std::wstring Library::GetLastError() {
        if (g_impl) {
            std::lock_guard<std::mutex> lock(g_impl->mutex);
            return g_impl->lastError;
        }
        return L"";
    }

    uint32_t Library::GetTargetPID() {
        return g_impl ? g_impl->tool->GetTargetPID() : 0;
    }

    void Library::SetStatusCallback(StatusCallback callback) {
        if (g_impl) {
            std::lock_guard<std::mutex> lock(g_impl->mutex);
            g_impl->statusCallback = callback;
        }
    }

    void Library::SetErrorCallback(ErrorCallback callback) {
        if (g_impl) {
            std::lock_guard<std::mutex> lock(g_impl->mutex);
            g_impl->errorCallback = callback;
        }
    }

} // namespace SysmonPatch