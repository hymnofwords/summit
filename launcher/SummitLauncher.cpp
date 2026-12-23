#include <windows.h>
#include <winhttp.h>
#include <filesystem>
#include <regex>
#include <string>
#include <vector>

namespace fs = std::filesystem;

static std::wstring get_exe_dir() {
    wchar_t buf[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, buf, MAX_PATH);
    return fs::path(std::wstring(buf, len)).parent_path().wstring();
}

static bool file_exists(const std::wstring& p) {
    DWORD attrs = GetFileAttributesW(p.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static std::wstring find_edge_path() {
    const wchar_t* candidates[] = {
        L"C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe",
        L"C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe"
    };
    for (const wchar_t* c : candidates) {
        if (file_exists(c)) return c;
    }
    return L"";
}

// R01-19: Capture actual `node --version` output and verify >= 22.5!
static bool check_node_version(const std::wstring& cwd, std::string& out_ver) {
    SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
    HANDLE hRead = nullptr, hWrite = nullptr;
    if (!CreatePipe(&hRead, &hWrite, &sa, 0)) return false;
    SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    si.hStdOutput = hWrite;
    si.hStdError = hWrite;
    PROCESS_INFORMATION pi{};
    std::wstring cmd = L"node.exe --version";

    BOOL ok = CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, cwd.c_str(), &si, &pi);
    CloseHandle(hWrite);
    if (!ok) {
        CloseHandle(hRead);
        return false;
    }

    char buf[128];
    DWORD readBytes = 0;
    while (ReadFile(hRead, buf, sizeof(buf) - 1, &readBytes, nullptr) && readBytes > 0) {
        buf[readBytes] = '\0';
        out_ver += buf;
    }
    CloseHandle(hRead);
    WaitForSingleObject(pi.hProcess, 4000);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    std::smatch m;
    std::regex re("v(\\d+)\\.(\\d+)\\.(\\d+)");
    if (!std::regex_search(out_ver, m, re)) return false;
    int major = std::stoi(m[1].str());
    int minor = std::stoi(m[2].str());
    return major > 22 || (major == 22 && minor >= 5);
}

// R01-19: Poll /api/health via WinHTTP instead of blind Sleep!
static bool check_health(INTERNET_PORT port) {
    HINTERNET hSession = WinHttpOpen(L"SummitLauncher/2.1", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return false;
    WinHttpSetTimeouts(hSession, 400, 400, 400, 400);
    HINTERNET hConnect = WinHttpConnect(hSession, L"127.0.0.1", port, 0);
    bool healthy = false;
    if (hConnect) {
        HINTERNET hReq = WinHttpOpenRequest(hConnect, L"GET", L"/api/health", nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
        if (hReq) {
            if (WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                WinHttpReceiveResponse(hReq, nullptr)) {
                DWORD status = 0, sz = sizeof(status);
                if (WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX)) {
                    healthy = (status == 200);
                }
            }
            WinHttpCloseHandle(hReq);
        }
        WinHttpCloseHandle(hConnect);
    }
    WinHttpCloseHandle(hSession);
    return healthy;
}

int wmain() {
    std::wstring root = get_exe_dir();
    std::wstring serverScript = root + L"\\src\\server.js";
    std::wstring catalogFile = root + L"\\data\\Summit-Data.json";

    if (!file_exists(serverScript) || !file_exists(catalogFile)) {
        MessageBoxW(
            nullptr,
            L"Summit 2.0 files (src\\server.js or data\\Summit-Data.json) were not found next to Summit.exe.\n\n"
            L"Offline repair: Keep Summit.exe inside the Summit 2.0 application directory.",
            L"Summit 2.0 — Missing Application Files",
            MB_ICONERROR | MB_OK
        );
        return 1;
    }

    std::string detectedVer;
    if (!check_node_version(root, detectedVer)) {
        std::wstring msg = L"Node.js runtime >= 22.5 (with built-in SQLite) is required.\nDetected: ";
        msg += detectedVer.empty() ? L"not found on PATH" : std::wstring(detectedVer.begin(), detectedVer.end());
        msg += L"\n\nOffline repair: Install Node.js 24 LTS x64 for Windows, then relaunch Summit.exe.\n"
               L"Your local SQLite profile in %LOCALAPPDATA%\\Summit2 is untouched.";
        MessageBoxW(nullptr, msg.c_str(), L"Summit 2.0 — Runtime Check", MB_ICONWARNING | MB_OK);
        return 2;
    }

    // R01-19: Detect running Summit instance or pick first available port in 4780..4799
    INTERNET_PORT chosenPort = 4780;
    bool reusedExisting = false;
    if (check_health(4780)) {
        reusedExisting = true;
    } else {
        for (INTERNET_PORT p = 4780; p < 4800; ++p) {
            if (!check_health(p)) { chosenPort = p; break; }
        }
    }

    PROCESS_INFORMATION srvPi{};
    if (!reusedExisting) {
        SetEnvironmentVariableW(L"SUMMIT_PORT", std::to_wstring(chosenPort).c_str());
        STARTUPINFOW srvSi{};
        srvSi.cb = sizeof(srvSi);
        srvSi.dwFlags = STARTF_USESHOWWINDOW;
        srvSi.wShowWindow = SW_HIDE;
        std::wstring srvCmd = L"node.exe \"" + serverScript + L"\"";
        if (!CreateProcessW(nullptr, srvCmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, root.c_str(), &srvSi, &srvPi)) {
            MessageBoxW(nullptr, L"Failed to launch Summit 2.0 local server.", L"Summit 2.0", MB_ICONERROR | MB_OK);
            return 3;
        }

        // Poll /api/health up to 10 seconds instead of blind sleep
        bool ready = false;
        for (int attempt = 0; attempt < 50; ++attempt) {
            if (check_health(chosenPort)) { ready = true; break; }
            if (WaitForSingleObject(srvPi.hProcess, 200) == WAIT_OBJECT_0) break;
        }
        if (!ready) {
            TerminateProcess(srvPi.hProcess, 0);
            CloseHandle(srvPi.hProcess);
            CloseHandle(srvPi.hThread);
            MessageBoxW(nullptr, L"Summit 2.0 local server did not pass readiness check in time.", L"Summit 2.0", MB_ICONERROR | MB_OK);
            return 4;
        }
    }

    std::wstring url = L"http://127.0.0.1:" + std::to_wstring(chosenPort);
    std::wstring edge = find_edge_path();

    // Isolated Edge profile directory so an already-open Edge browser NEVER steals the window lifecycle!
    wchar_t localAppData[MAX_PATH];
    GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, MAX_PATH);
    std::wstring edgeProfile = std::wstring(localAppData) + L"\\Summit2\\EdgeAppProfile";

    if (!edge.empty()) {
        STARTUPINFOW uiSi{};
        uiSi.cb = sizeof(uiSi);
        PROCESS_INFORMATION uiPi{};
        std::wstring uiCmd = L"\"" + edge + L"\" --user-data-dir=\"" + edgeProfile + L"\" --app=" + url + L" --window-size=1366,860";
        if (CreateProcessW(nullptr, uiCmd.data(), nullptr, nullptr, FALSE, 0, nullptr, root.c_str(), &uiSi, &uiPi)) {
            WaitForSingleObject(uiPi.hProcess, INFINITE);
            CloseHandle(uiPi.hProcess);
            CloseHandle(uiPi.hThread);
        } else {
            ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            if (!reusedExisting) WaitForSingleObject(srvPi.hProcess, INFINITE);
        }
    } else {
        ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        if (!reusedExisting) WaitForSingleObject(srvPi.hProcess, INFINITE);
    }

    if (!reusedExisting) {
        TerminateProcess(srvPi.hProcess, 0);
        CloseHandle(srvPi.hProcess);
        CloseHandle(srvPi.hThread);
    }
    return 0;
}
