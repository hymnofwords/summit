// Build tool: gives the window program Summit's icon and version details.
// It is linked with summit.res.o, so it copies those resources from itself. Usage: brand.exe Summit.exe
#include <windows.h>
#include <cstdio>
#include <string>
#include <vector>

struct Entry { bool numeric; WORD id; std::wstring name; WORD lang; };

static BOOL CALLBACK on_lang(HMODULE, LPCWSTR, LPCWSTR name, WORD lang, LONG_PTR out) {
    const bool numeric = IS_INTRESOURCE(name);
    ((std::vector<Entry>*)out)->push_back({ numeric, numeric ? (WORD)(ULONG_PTR)name : (WORD)0, numeric ? L"" : name, lang });
    return TRUE;
}
static BOOL CALLBACK on_name(HMODULE m, LPCWSTR type, LPWSTR name, LONG_PTR out) {
    return EnumResourceLanguagesW(m, type, name, on_lang, out);
}
static LPCWSTR key(const Entry& e) { return e.numeric ? MAKEINTRESOURCEW(e.id) : e.name.c_str(); }

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 2;
    LPCWSTR types[] = { RT_ICON, RT_GROUP_ICON, RT_VERSION };
    std::vector<Entry> old[3], own[3];
    HMODULE target = LoadLibraryExW(argv[1], nullptr, LOAD_LIBRARY_AS_DATAFILE), self = GetModuleHandleW(nullptr);
    if (!target) return 3;
    for (int i = 0; i < 3; ++i) {
        EnumResourceNamesW(target, types[i], on_name, (LONG_PTR)&old[i]);
        EnumResourceNamesW(self, types[i], on_name, (LONG_PTR)&own[i]);
    }
    FreeLibrary(target);
    HANDLE update = BeginUpdateResourceW(argv[1], FALSE);
    if (!update) return 4;
    bool ok = true;
    for (int i = 0; i < 3; ++i) {
        ok = ok && !own[i].empty();
        for (const Entry& e : old[i]) ok = UpdateResourceW(update, types[i], key(e), e.lang, nullptr, 0) && ok;
        for (const Entry& e : own[i]) {
            HRSRC r = FindResourceExW(self, types[i], key(e), e.lang);
            ok = UpdateResourceW(update, types[i], key(e), e.lang, LockResource(LoadResource(self, r)), SizeofResource(self, r)) && ok;
        }
    }
    return EndUpdateResourceW(update, !ok) && ok ? 0 : 5;
}
