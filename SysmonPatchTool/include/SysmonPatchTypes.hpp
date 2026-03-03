#ifndef SYSMONPATCH_TYPES_HPP
#define SYSMONPATCH_TYPES_HPP

#include <string>
#include <functional>
#include <cstdint>

namespace SysmonPatch {

    enum class PatchResult {
        Success,
        AlreadyPatched,
        NotInitialized,
        ProcessNotFound,
        AccessDenied,
        MemoryError,
        UnknownError
    };

    enum class PatchStatus {
        Uninitialized,
        Initialized,
        Patched,
        Restored,
        Error
    };

    using PatchCallback = std::function<void()>;
    using StatusCallback = std::function<void(PatchStatus)>;
    using ErrorCallback = std::function<void(const std::wstring&)>;

    struct PatchConfig {
        uint32_t restoreDelayMs = 30000;
        uint32_t eventCheckIntervalMs = 500;
        uint32_t eventAgeThresholdSec = 10;
        bool autoRestore = true;
        bool enableLogging = true;
        std::wstring logPath;
    };

    struct PatchInfo {
        uint32_t targetPID;
        PatchStatus status;
        std::wstring lastEventTime;
        bool isDebugPrivilegeEnabled;
    };

} // namespace SysmonPatch

#endif // SYSMONPATCH_TYPES_HPP