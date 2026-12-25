// Summit.exe: one self-contained file.
// The app (Node.js, databases, compiler, statements) is a 7z archive appended to this program.
// First run unpacks it to %LOCALAPPDATA%\Summit2\app. Every run starts the local server
// and opens Summit's own window (launcher/window). Progress lives in %LOCALAPPDATA%\Summit2 and is never touched.
// Built by scripts/build-exe.js, which defines SUMMIT_BUILD and SUMMIT_UNPACKED_MB.
#include <winsock2.h>
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <winhttp.h>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

static const wchar_t* TITLE = L"Summit";

static int fail(const std::wstring& msg) {
    MessageBoxW(nullptr, msg.c_str(), TITLE, MB_ICONERROR | MB_OK);
    return 1;
}

static std::wstring env(const wchar_t* name) {
    std::wstring value(32768, L'\0');
    value.resize(GetEnvironmentVariableW(name, value.data(), (DWORD)value.size()));
    return value;
}

// GCC cannot open paths outside the system code page, so give it the 8.3 form of non-ASCII paths.
static std::wstring compiler_safe(const std::wstring& p) {
    bool ascii = true;
    for (wchar_t c : p) ascii = ascii && c < 128;
    if (ascii) return p;
    std::wstring s(32768, L'\0');
    s.resize(GetShortPathNameW(p.c_str(), s.data(), (DWORD)s.size()));
    return s.empty() ? p : s;
}

static bool write_resource(int id, const fs::path& out) {
    HRSRC r = FindResourceW(nullptr, MAKEINTRESOURCEW(id), RT_RCDATA);
    if (!r) return false;
    std::ofstream f(out, std::ios::binary);
    f.write((const char*)LockResource(LoadResource(nullptr, r)), SizeofResource(nullptr, r));
    return f.good();
}

// ---------- First run and upgrades ----------

static bool setup_cancelled = false;

static LRESULT CALLBACK setup_proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_CLOSE) { setup_cancelled = true; return 0; }
    if (m == WM_CTLCOLORSTATIC) {
        SetTextColor((HDC)w, RGB(242, 223, 196));
        SetBkMode((HDC)w, TRANSPARENT);
        return (LRESULT)GetClassLongPtrW(h, GCLP_HBRBACKGROUND);
    }
    return DefWindowProcW(h, m, w, l);
}

static HWND open_setup_window(HWND& bar) {
    HINSTANCE inst = GetModuleHandleW(nullptr);
    INITCOMMONCONTROLSEX icc{ sizeof(icc), ICC_PROGRESS_CLASS };
    InitCommonControlsEx(&icc);
    WNDCLASSW wc{};
    wc.lpfnWndProc = setup_proc;
    wc.hInstance = inst;
    wc.lpszClassName = L"SummitSetup";
    wc.hbrBackground = CreateSolidBrush(RGB(5, 8, 15));
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursorW(nullptr, (LPCWSTR)IDC_ARROW);
    RegisterClassW(&wc);

    const double k = GetDpiForSystem() / 96.0;
    auto px = [k](int v) { return (int)(v * k); };
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
    RECT r{ 0, 0, px(440), px(128) };
    AdjustWindowRect(&r, style, FALSE);
    const int w = r.right - r.left, h = r.bottom - r.top;
    HWND win = CreateWindowW(L"SummitSetup", TITLE, style,
        (GetSystemMetrics(SM_CXSCREEN) - w) / 2, (GetSystemMetrics(SM_CYSCREEN) - h) / 2, w, h, nullptr, nullptr, inst, nullptr);
    HWND text = CreateWindowW(L"STATIC", L"Getting Summit ready. This happens once and takes a minute or two.",
        WS_CHILD | WS_VISIBLE, px(24), px(24), px(392), px(40), win, nullptr, inst, nullptr);
    HFONT font = CreateFontW(-px(15), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    SendMessageW(text, WM_SETFONT, (WPARAM)font, TRUE);
    bar = CreateWindowW(PROGRESS_CLASSW, nullptr, WS_CHILD | WS_VISIBLE, px(24), px(80), px(392), px(14), win, nullptr, inst, nullptr);
    ShowWindow(win, SW_SHOW);
    UpdateWindow(win);
    return win;
}

// Runs 7-Zip on this exe and mirrors its percentage in the progress bar.
static bool unpack(const fs::path& sevenZip, const std::wstring& self, const fs::path& dest, HWND bar) {
    SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return false;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = wr;
    PROCESS_INFORMATION pi{};
    std::wstring cmd = L"\"" + sevenZip.wstring() + L"\" x \"" + self + L"\" -o\"" + dest.wstring() + L"\" -y -bso0 -bse0 -bsp1";
    BOOL ok = CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(wr);
    if (!ok) { CloseHandle(rd); return false; }

    int number = 0;
    while (true) {
        DWORD avail = 0;
        while (PeekNamedPipe(rd, nullptr, 0, nullptr, &avail, nullptr) && avail > 0) {
            char buf[256];
            DWORD n = 0;
            if (!ReadFile(rd, buf, sizeof(buf), &n, nullptr)) break;
            for (DWORD i = 0; i < n; ++i) {
                if (buf[i] >= '0' && buf[i] <= '9') number = (number * 10 + buf[i] - '0') % 1000;
                else { if (buf[i] == '%') SendMessageW(bar, PBM_SETPOS, number, 0); number = 0; }
            }
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
        if (setup_cancelled) TerminateProcess(pi.hProcess, 1);
        if (WaitForSingleObject(pi.hProcess, 50) == WAIT_OBJECT_0) break;
    }
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(rd);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return code == 0;
}

static std::string installed_build(const fs::path& app) {
    std::ifstream f(app / L"build.txt");
    std::string s;
    std::getline(f, s);
    return s;
}

static bool install(const fs::path& base, const fs::path& app, const std::wstring& self) {
    std::error_code ec;
    const fs::path fresh = base / L"app.new", old = base / L"app.old", tools = base / L"setup";
    fs::remove_all(fresh, ec);
    fs::remove_all(old, ec);
    fs::create_directories(tools, ec);

    ULARGE_INTEGER freeBytes{};
    if (GetDiskFreeSpaceExW(base.c_str(), &freeBytes, nullptr, nullptr) && freeBytes.QuadPart / 1048576 < SUMMIT_UNPACKED_MB + 200) {
        fail(L"Summit needs about " + std::to_wstring((SUMMIT_UNPACKED_MB + 200) / 1024.0).substr(0, 3) + L" GB of free space on this drive:\n" + base.wstring());
        return false;
    }

    HWND bar = nullptr;
    HWND win = open_setup_window(bar);
    const bool ok = write_resource(10, tools / L"7z.exe") && write_resource(11, tools / L"7z.dll")
        && unpack(tools / L"7z.exe", self, fresh, bar);
    DestroyWindow(win);
    fs::remove_all(tools, ec);
    if (!ok) {
        fs::remove_all(fresh, ec);
        if (!setup_cancelled) fail(L"Summit could not be unpacked. Download Summit.exe again and retry.\n\nYour progress is safe.");
        return false;
    }

    if (fs::exists(app)) {
        fs::rename(app, old, ec);
        if (ec) {
            fs::remove_all(fresh, ec);
            fail(L"An older Summit is still running. Close it, then open Summit again to finish the update.");
            return false;
        }
    }
    fs::rename(fresh, app, ec);
    if (ec) {
        std::error_code ignored;
        fs::rename(old, app, ignored);
        fail(L"Summit could not be installed in:\n" + app.wstring());
        return false;
    }
    fs::remove_all(old, ec);
    return true;
}

// ---------- Server ----------

static bool port_is_free(int port) {
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons((u_short)port);
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    BOOL yes = TRUE;
    setsockopt(s, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (char*)&yes, sizeof(yes));
    const bool ok = bind(s, (sockaddr*)&a, sizeof(a)) == 0;
    closesocket(s);
    return ok;
}

static bool summit_answers(int port) {
    bool found = false;
    HINTERNET session = WinHttpOpen(L"Summit", WINHTTP_ACCESS_TYPE_NO_PROXY, nullptr, nullptr, 0);
    WinHttpSetTimeouts(session, 1000, 1000, 1000, 1000);
    HINTERNET conn = WinHttpConnect(session, L"127.0.0.1", (INTERNET_PORT)port, 0);
    HINTERNET req = WinHttpOpenRequest(conn, L"GET", L"/api/health", nullptr, nullptr, nullptr, 0);
    if (WinHttpSendRequest(req, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(req, nullptr)) {
        char buf[512];
        DWORD n = 0;
        if (WinHttpReadData(req, buf, sizeof(buf), &n)) found = std::string(buf, n).find("\"Summit 2.0\"") != std::string::npos;
    }
    WinHttpCloseHandle(req);
    WinHttpCloseHandle(conn);
    WinHttpCloseHandle(session);
    return found;
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    std::wstring self(32768, L'\0');
    self.resize(GetModuleFileNameW(nullptr, self.data(), (DWORD)self.size()));
    const fs::path base = fs::path(env(L"LOCALAPPDATA")) / L"Summit2";
    const fs::path app = base / L"app";
    std::error_code ec;
    fs::create_directories(base, ec);

    // Only one Summit.exe may unpack or start the server at a time.
    HANDLE gate = CreateMutexW(nullptr, FALSE, L"Local\\SummitStart");
    WaitForSingleObject(gate, INFINITE);
    if (installed_build(app) != SUMMIT_BUILD && !install(base, app, self)) return 1;

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    int port = 0;
    bool reuse = false;
    for (int p = 4780; p < 4800 && !port; ++p) {
        if (port_is_free(p)) port = p;
        else if (summit_answers(p)) { port = p; reuse = true; }
    }
    if (!port) return fail(L"Ports 4780 to 4799 are all in use, so Summit cannot start.");

    // Closing this handle, even through a crash, also stops the server and any running solution.
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    if (!reuse) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limits, sizeof(limits));

        const std::wstring oldPath = env(L"PATH"), oldTmp = env(L"TMP"), oldTemp = env(L"TEMP");
        const std::wstring toolchain = (app / L"toolchain").wstring(), safeToolchain = compiler_safe(toolchain);
        SetEnvironmentVariableW(L"PATH", (safeToolchain + L"\\bin;" + oldPath).c_str());
        // Without this, GCC expands the 8.3 path back to the one it cannot open.
        if (safeToolchain != toolchain) SetEnvironmentVariableW(L"GCC_EXEC_PREFIX", (fs::path(safeToolchain).generic_wstring() + L"/lib/gcc/").c_str());
        SetEnvironmentVariableW(L"TMP", compiler_safe(oldTmp).c_str());
        SetEnvironmentVariableW(L"TEMP", compiler_safe(oldTemp).c_str());
        SetEnvironmentVariableW(L"SUMMIT_PORT", std::to_wstring(port).c_str());
        SetEnvironmentVariableW(L"SUMMIT_LIBRARY_DIR", (app / L"library").c_str());
        SetEnvironmentVariableW(L"SUMMIT_BOOKS_DIR", (base / L"Books").c_str());

        STARTUPINFOW si{};
        si.cb = sizeof(si);
        PROCESS_INFORMATION srv{};
        std::wstring cmd = L"\"" + (app / L"runtime\\node.exe").wstring() + L"\" \"" + (app / L"src\\server.js").wstring() + L"\"";
        if (!CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | CREATE_SUSPENDED, nullptr, app.c_str(), &si, &srv))
            return fail(L"Summit could not start its local server. Delete this folder and open Summit again:\n" + app.wstring());
        AssignProcessToJobObject(job, srv.hProcess);
        ResumeThread(srv.hThread);
        SetEnvironmentVariableW(L"PATH", oldPath.c_str());

        bool ready = false;
        for (int i = 0; i < 300 && !ready; ++i) {
            ready = summit_answers(port);
            if (!ready && WaitForSingleObject(srv.hProcess, 100) == WAIT_OBJECT_0) break;
        }
        if (!ready) return fail(L"Summit's local server did not start.\n\nYour progress is safe in:\n" + base.wstring());
    }
    ReleaseMutex(gate);

    const std::wstring url = L"http://127.0.0.1:" + std::to_wstring(port);
    SetEnvironmentVariableW(L"SUMMIT_URL", url.c_str());
    SetEnvironmentVariableW(L"SUMMIT_HOME", base.c_str());
    SetEnvironmentVariableW(L"SUMMIT_EXE", self.c_str());
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION ui{};
    // The window is Summit's own program. When it ends, Summit was closed.
    std::wstring cmd = L"\"" + (app / L"window\\Summit.exe").wstring() + L"\"";
    if (!CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, base.c_str(), &si, &ui))
        return fail(L"Summit could not open its window. Delete this folder and open Summit again:\n" + app.wstring());
    WaitForSingleObject(ui.hProcess, INFINITE);
    CloseHandle(job);
    return 0;
}
