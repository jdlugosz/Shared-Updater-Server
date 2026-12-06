// Shared Updater Server (Text and binary utilities) - include/updater/uri.hpp
// <github.com/jdlugosz/Shared-Updater-Server> - © 2026 John Długosz. See LICENSE.

#pragma once
#include <string_view>

namespace updater {
[[nodiscard]] bool valid_https_url(std::string_view url);
}
