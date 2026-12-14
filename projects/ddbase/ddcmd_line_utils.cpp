#include "ddbase/stdafx.h"
#include "ddbase/ddcmd_line_utils.h"
#include "ddbase/ddexec_guard.hpp"
#include <windows.h>
#include <shellapi.h>
#pragma comment(lib, "Shell32.lib")
namespace NSP_DD {

bool ddcmd_line_utils::get_cmds(std::vector<std::wstring>& cmds)
{
    return parse_cmds(::GetCommandLineW(), cmds);
}

bool ddcmd_line_utils::parse_cmds(const std::wstring& cmd_line, std::vector<std::wstring>& cmds)
{
    cmds.clear();
    int count = 0;
    LPWSTR* values = ::CommandLineToArgvW(cmd_line.c_str(), &count);
    if (values == nullptr) {
        return false;
    }
    const ddexec_guard release_args([values] { ::LocalFree(values); });
    cmds.reserve(static_cast<std::size_t>(count));
    for (int index = 0; index < count; ++index) {
        cmds.emplace_back(values[index]);
    }
    return true;
}

std::wstring ddcmd_line_utils::quote_arg(std::wstring_view value)
{
    if (value.empty()) {
        return L"\"\"";
    }
    if (value.find_first_of(L" \t\n\v\"") == std::wstring_view::npos) {
        return std::wstring(value);
    }
    std::wstring result = L"\"";
    std::size_t backslash_count = 0;
    for (const wchar_t character : value) {
        if (character == L'\\') {
            ++backslash_count;
        } else if (character == L'\"') {
            result.append(backslash_count * 2 + 1, L'\\');
            result.push_back(character);
            backslash_count = 0;
        } else {
            result.append(backslash_count, L'\\');
            backslash_count = 0;
            result.push_back(character);
        }
    }
    result.append(backslash_count * 2, L'\\');
    result.push_back(L'\"');
    return result;
}

} // namespace NSP_DD

