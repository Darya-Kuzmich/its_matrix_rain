#include "signals.h"

namespace sgnl {

volatile std::sig_atomic_t g_running = 1;
volatile std::sig_atomic_t g_resized = 0;

extern "C" void on_sigint(int) {
	g_running = 0;
}

extern "C" void on_sigwinch(int) {
	g_resized = 1;
}

bool setup_signals() {
	struct sigaction sa{};
	sigemptyset(&sa.sa_mask);

	sa.sa_flags = 0;
	sa.sa_handler = on_sigint;

	if (sigaction(SIGINT, &sa, nullptr) == -1) {
		return false;
	}
	if (sigaction(SIGTERM, &sa, nullptr) == -1) {
		return false;
	}

	sa.sa_flags = SA_RESTART;
	sa.sa_handler = on_sigwinch;

	if (sigaction(SIGWINCH, &sa, nullptr) == -1) {
		return false;
	}

	return true;
}

}  // sgnl
