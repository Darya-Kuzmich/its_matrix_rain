#pragma once

#include <csignal>

namespace sgnl {

extern volatile std::sig_atomic_t g_running;
extern volatile std::sig_atomic_t g_resized;

[[nodiscard]] bool setup_signals();

}  // sgnl
