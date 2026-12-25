#include "config.h"
#include "random_utils.h"

#include <random>
#include <string_view>

namespace {

std::mt19937& rng() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

}  // namespace

namespace utils {

int rand_int(int min_val, int max_val) {
	std::uniform_int_distribution<int> dist(min_val, max_val);
	return dist(rng());
}

char get_random_char() {
	constexpr std::string_view charset =
		"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
		"!@#$%^&*()-_+=[]{}<>?/|;:~";	
	
	return charset[rand_int(0, static_cast<int>(charset.size()) - 1)];
}

std::string_view get_random_glyph() {
    const auto idx = rand_int(0, static_cast<int>(config::glyphs::katakana.size()) - 1);
    return config::glyphs::katakana[idx];
}

}  // namespace utils
