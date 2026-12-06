// Shared Updater Server (Text and binary utilities) - include/updater/json.hpp
// <github.com/jdlugosz/Shared-Updater-Server> - © 2026 John Długosz. See LICENSE.

#pragma once
#include <string>
#include <string_view>

namespace updater {
[[nodiscard]] std::string json_quote(std::string_view text);
}
