// Shared Updater Server (Text and binary utilities) - include/updater/result.hpp
// <github.com/jdlugosz/Shared-Updater-Server> - © 2026 John Długosz. See LICENCE.

#pragma once
#include <expected>
#include <string>

namespace updater {
template<class T> using Result = std::expected<T, std::string>;
}
