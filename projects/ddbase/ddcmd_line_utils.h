#ifndef ddbase_ddcmd_line_utils_h_
#define ddbase_ddcmd_line_utils_h_

#include "ddbase/dddef.h"
#include <string>
#include <string_view>

namespace NSP_DD {
class ddcmd_line_utils
{
public:
    static bool get_cmds(std::vector<std::wstring>& cmds);
    static bool parse_cmds(const std::wstring& cmd_line, std::vector<std::wstring>& cmds);
    static std::wstring quote_arg(std::wstring_view value);
};
} // namespace NSP_DD
#endif // ddbase_ddcmd_line_utils_h_
