#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <cwctype>
#include <cstdio>
#include <functional>
#include <mutex>

namespace clip {

inline bool isWebPage(const std::wstring& u) {
    std::wstring l = u;
    for (auto& c : l) c = (wchar_t)towlower(c);
    if (l.compare(0, 7, L"http://") != 0 && l.compare(0, 8, L"https://") != 0) return false;
    size_t q = l.find_first_of(L"?#");
    std::wstring path = q == std::wstring::npos ? l : l.substr(0, q);
    static const wchar_t* media[] = {L".mp3", L".m4a", L".aac", L".wav", L".wma", L".flac", L".ogg", L".opus", L".mp4", L".webm", L".m4b", L".aif", L".aiff"};
    for (const wchar_t* e : media) {
        size_t n = wcslen(e);
        if (path.size() > n && path.compare(path.size() - n, n, e) == 0) return false;
    }
    return true;
}
static const wchar_t* const NO_MEDIA = L"Windows is missing its Media Feature Pack, install it to play sounds";

inline bool mediaReady() {
    static const bool ok = [] {
        wchar_t dir[MAX_PATH] = {0};
        const UINT n = GetSystemDirectoryW(dir, MAX_PATH);
        if (!n || n >= MAX_PATH) return false;
        const std::wstring base(dir);
        return LoadLibraryW((base + L"\\mfplat.dll").c_str()) != nullptr && LoadLibraryW((base + L"\\mfreadwrite.dll").c_str()) != nullptr;
    }();
    return ok;
}

inline std::wstring toolsDir() {
    // Per-user folder instead of the shared ProgramData folder: other local users cannot plant a fake yt-dlp.exe here.
    wchar_t pd[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", pd, MAX_PATH);
    std::wstring base = (n && n < MAX_PATH) ? pd : L"C:\\ProgramData";
    return base + L"\\KRM\\tools";
}
inline long long fileSize(const std::wstring& p) {
    WIN32_FILE_ATTRIBUTE_DATA a{};
    if (!GetFileAttributesExW(p.c_str(), GetFileExInfoStandard, &a)) return -1;
    return ((long long)a.nFileSizeHigh << 32) | a.nFileSizeLow;
}
inline std::wstring widen(const std::string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring w(n > 0 ? n - 1 : 0, L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], n);
    return w;
}
inline std::string narrow(const std::wstring& w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string s(n > 0 ? n - 1 : 0, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, &s[0], n, nullptr, nullptr);
    return s;
}

inline void logLine(const std::wstring& line) {
    const std::wstring path = toolsDir() + L"\\clip.log";
    const long long sz = fileSize(path);
    FILE* f = _wfopen(path.c_str(), sz > 200000 ? L"wb" : L"ab");
    if (!f) return;
    SYSTEMTIME t; GetLocalTime(&t);
    fprintf(f, "%02d:%02d:%02d  %s\n", t.wHour, t.wMinute, t.wSecond, narrow(line).c_str());
    fclose(f);
}


}
