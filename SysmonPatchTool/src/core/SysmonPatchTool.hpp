#ifndef SYSMON_PATCH_TOOL_HPP
#define SYSMON_PATCH_TOOL_HPP

#include <Windows.h>
#include <winevt.h>
#include <string>
#include <functional>
#include <cstdint>

#pragma comment(lib, "wbemuuid.lib")
#pragma comment(lib, "Advapi32.lib")
#pragma comment(lib, "wevtapi.lib")

class SysmonPatchTool {
public:
    SysmonPatchTool();
    ~SysmonPatchTool();

    bool Initialize();
    bool IsInitialized() const;
    bool Patch(std::function<void()> onPatched);
    bool IsPatched() const;
    bool Restore();
    uint32_t GetTargetPID() const;
    std::wstring GetLastEventTime() const;

private:
    bool m_bInitialized;
    bool m_bIsPatched;
    HANDLE m_hProcess;
    PVOID m_pNtWriteFile;
    uint32_t m_targetPID;

    struct ThreadParams {
        SysmonPatchTool* instance;
        std::function<void()> callback;
    };

    static DWORD WINAPI WaitThread(LPVOID param);
    static DWORD WINAPI RestoreThread(LPVOID param);

    uint32_t FindTargetPID();
    std::wstring GetLastSysmonEventTime() const;
    bool IsOlderThan(const std::wstring& isoTime, DWORD seconds) const;
    void EnableDebugPrivilege();
};

#endif // SYSMON_PATCH_TOOL_HPP