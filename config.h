#pragma once

#include <array>
#include <chrono>
#include <string_view>

namespace config {

struct ColorTheme {
    std::string_view name;
    std::string_view head;
    std::string_view body;
    std::string_view tail;
};

namespace color {
    constexpr std::string_view reset  = "\033[0m";
    constexpr std::string_view green  = "\033[32m";
    constexpr std::string_view bright_green = "\033[92m";
    constexpr std::string_view blue = "\033[34m";
    constexpr std::string_view bright_blue = "\033[94m";
    constexpr std::string_view cyan = "\033[36m";
    constexpr std::string_view bright_cyan = "\033[96m";
    constexpr std::string_view red = "\033[31m";
    constexpr std::string_view bright_red = "\033[91m";
    constexpr std::string_view purple = "\033[35m";
    constexpr std::string_view bright_purple = "\033[95m";
    constexpr std::string_view yellow = "\033[33m";
    constexpr std::string_view bright_yellow = "\033[93m";
    constexpr std::string_view bright_white = "\033[1;97m";

    inline constexpr std::array<ColorTheme, 6> themes{{
        {"green", bright_white, bright_green, green},
        {"blue", bright_white, bright_blue, blue},
        {"cyan", bright_white, bright_cyan, cyan},
        {"red", bright_yellow, bright_red, red},
        {"purple", bright_white, bright_purple, purple},
        {"yellow", bright_white, bright_yellow, yellow}
    }};
}  // namespace color

namespace speed {
    constexpr int high = 1;
    constexpr int middle = 2;
    constexpr int low = 3;
}  // namespace speed

namespace frame {
    constexpr std::chrono::milliseconds default_delay{45};
    constexpr std::chrono::milliseconds min_delay{10};
    constexpr std::chrono::milliseconds max_delay{200};
    constexpr std::chrono::milliseconds step{5};
}  // namespace frame

namespace commands {
    constexpr std::string_view top_left = "\033[H";
    constexpr std::string_view hide_cursor = "\033[?25l";
    constexpr std::string_view show_cursor = "\033[?25h";
    constexpr std::string_view clear_screen = "\033[2J";
    constexpr std::string_view screen_buff = "\033[?1049h";
    constexpr std::string_view original_screen = "\033[?1049l";
}

namespace glyphs {
    inline constexpr std::array<std::string_view, 67> katakana{{
        "ｱ", "ｲ", "ｳ", "ｴ", "ｵ", "ｶ", "ｷ", "ｸ", "ｹ", "ｺ",
        "ｻ", "ｼ", "ｽ", "ｾ", "ｿ", "ﾀ", "ﾁ", "ﾂ", "ﾃ", "ﾄ",
        "ﾅ", "ﾆ", "ﾇ", "ﾈ", "ﾉ", "ﾊ", "ﾋ", "ﾌ", "ﾍ", "ﾎ",
        "ﾏ", "ﾐ", "ﾑ", "ﾒ", "ﾓ", "ﾔ", "ﾕ", "ﾖ", "ﾗ", "ﾘ",
        "ﾙ", "ﾚ", "ﾛ", "ﾜ", "ｦ", "ﾝ",
        "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
        "Z", ":", ".", "\"", "=", "*", "+", "-", "<", ">", "¦"
    }};
}  // namespace glyphs

}  // namespace config
