// Shared Updater Server (Service) - include/updater/service.hpp
// <github.com/jdlugosz/Shared-Updater-Server> - © 2026 John Długosz. See LICENCE.

#pragma once
#include "updater/config.hpp"

namespace updater {
int run_service(ServerConfig config, std::unique_ptr<const Catalog> catalog);
}
