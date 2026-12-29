// What Home Invasions tells when it finds no homes: with no VI Interiors, an old one, one that still makes its buildings, and one without known homes.
// The same file is also the stand-in for addon-packs.asi (/DSTANDIN; with /DOLD without the functions).
#include <windows.h>
#ifdef STANDIN
#ifndef OLD
#define GIVES extern "C" __declspec(dllexport)
static int g_count = 0;
GIVES void SetCount(int n) { g_count = n; }
GIVES int WINAPI ViInteriorsApi() { return 5; }
GIVES int WINAPI ViInteriorCount() { return g_count; }
GIVES int WINAPI ViInteriorName(int, char*, int) { return -1; }
GIVES int WINAPI ViInteriorPlace(int, float*) { return 0; }
GIVES int WINAPI ViPlayerInterior() { return -1; }
GIVES int WINAPI ViInteriorPeople(int, void*, int) { return 0; }
#endif
#else
#include <cstdio>
#include <cstring>
#include "../src/start.h"
int bad = 0;
void check(const char* when, start::Lacks want, const char* words) {
    const auto is = start::lacks(); const char* said = start::tells(is);
    const bool ok = is == want && (words ? said && strstr(said, words) : !said);
    printf("%s  %s: %s\n", ok ? "ok " : "BAD", when, said ? said : "(nothing)"); bad += !ok;
}
int main() {
    check("no VI Interiors", start::Lacks::Mod, "did not find it");
    HMODULE old = LoadLibraryW(L"old\\addon-packs.asi"); if (!old) return puts("no old stand-in"), 1;
    check("an old one", start::Lacks::Newer, "newer VI Interiors");
    FreeLibrary(old);
    HMODULE mod = LoadLibraryW(L"new\\addon-packs.asi"); if (!mod) return puts("no stand-in"), 1;
    check("its first start", start::Lacks::Buildings, nullptr);
    reinterpret_cast<void (*)(int)>(GetProcAddress(mod, "SetCount"))(3);
    check("buildings, no known homes", start::Lacks::Homes, "none of the homes");
    return bad;
}
#endif
