// Shared Updater Server (HTTP) - src/request.cpp
// <github.com/jdlugosz/Shared-Updater-Server> - © 2026 John Długosz. See LICENSE.

#include "updater/request.hpp"
#include "updater/identifier.hpp"

#include <optional>

namespace updater {
namespace {

std::optional<std::string> canonical_route_identifier(std::string_view text)
{
    if (text.empty() || text.size() > 64) return std::nullopt;
    std::string canonical(text);
    for (auto& c : canonical) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    if (!valid_catalog_identifier(canonical, true)) return std::nullopt;
    return canonical;
}

} // namespace

std::expected<CheckRequest, RouteError> parse_check_target(std::string_view target)
{
    constexpr std::string_view prefix = "/updchk/";
    if (!target.starts_with(prefix)) return std::unexpected(RouteError::not_found);
    if (target.size() > 256 || target.find_first_of("#%") != target.npos)
        return std::unexpected(RouteError::invalid);
    const auto question = target.find('?');
    auto path = target.subview(0, question);
    path.remove_prefix(prefix.size());
    const auto id_end = path.find('/');
    if (id_end == path.npos) return std::unexpected(RouteError::invalid);
    const auto id = parse_uuid(path.subview(0, id_end));
    path.remove_prefix(id_end + 1);
    const auto publisher_end = path.find('/');
    if (publisher_end == path.npos) return std::unexpected(RouteError::invalid);
    const auto publisher = canonical_route_identifier(path.subview(0, publisher_end));
    auto suite = canonical_route_identifier(path.subview(publisher_end + 1));
    if (!id || !publisher || !suite) return std::unexpected(RouteError::invalid);
    CheckRequest request{*id, std::move(*suite)};

    if (question != target.npos) {
        constexpr std::string_view platform_parameter = "platform=";
        auto query = target.subview(question + 1);
        for (;;) {
            const auto separator = query.find('&');
            const auto parameter = query.subview(0, separator);
            if (!parameter.starts_with(platform_parameter)) return std::unexpected(RouteError::invalid);
            const auto platform = parameter.subview(platform_parameter.size());
            if (!valid_catalog_identifier(platform)) return std::unexpected(RouteError::invalid);
            request.platforms.emplace_back(platform);
            if (separator == query.npos) break;
            query.remove_prefix(separator + 1);
        }
    }
    if (*publisher != check_publisher) return std::unexpected(RouteError::not_found);
    return request;
}

} // namespace updater
