#pragma once

#include <string_view>

namespace sentinel {

[[nodiscard]] auto version() noexcept -> std::string_view;

}
