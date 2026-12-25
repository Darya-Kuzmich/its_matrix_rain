#pragma once

#include <string_view>

namespace utils {

[[nodiscard]] int rand_int(int min_val, int max_val);
[[nodiscard]] char get_random_char();
[[nodiscard]] std::string_view get_random_glyph();

}  // namespace utils
