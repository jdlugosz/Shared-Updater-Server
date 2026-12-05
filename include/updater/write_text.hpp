// Shared Updater Server (Text and binary utilities) - include/updater/write_text.hpp
// <github.com/jdlugosz/Shared-Updater-Server> - © 2026 John Długosz. See LICENCE.

#pragma once

#include <iterator>
#include <ostream>
#include <string_view>

namespace updater {

inline std::ostream& write_text(std::ostream& out, std::string_view text)
{
    return out.write(text.empty() ? "" : text.data(), std::ssize(text));
}

} // namespace updater
