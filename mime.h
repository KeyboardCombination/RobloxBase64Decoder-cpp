#pragma once
#include <string>
#include <map>

// https://developer.mozilla.org/en-US/docs/Web/HTTP/Guides/MIME_types/Common_types
// also referenced from Roblox.exe 0.3.783.0

inline std::map<std::string, std::string> mimeMap{
    {"image/jpeg", ".jpeg"},
    {"image/bmp", ".bmp"},
    {"image/vnd.microsoft.icon", ".ico"},
    {"image/png", ".png"},
    {"image/tga", ".tga"},
    {"audio/x-wav", ".wav"},
};