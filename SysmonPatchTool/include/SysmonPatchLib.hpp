#ifndef SYSMONPATCH_LIB_HPP
#define SYSMONPATCH_LIB_HPP

#include "SysmonPatchTypes.hpp"

#define SYSMONPATCH_API

namespace SysmonPatch {

    class SYSMONPATCH_API Library {
    public:
        static bool Initialize();
        static bool IsInitialized();
        static void Shutdown();

        static PatchResult Patch(PatchCallback callback = nullptr);
        static bool IsPatched();
        static PatchResult Restore();

        static void SetConfig(const PatchConfig& config);
        static PatchConfig GetConfig();

        static PatchStatus GetStatus();
        static std::wstring GetLastError();
        static uint32_t GetTargetPID();

        static void SetStatusCallback(StatusCallback callback);
        static void SetErrorCallback(ErrorCallback callback);
    };

} // namespace SysmonPatch

#endif // SYSMONPATCH_LIB_HPP