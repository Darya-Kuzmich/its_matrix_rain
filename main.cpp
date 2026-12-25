#include "canvas.h"
#include "controller.h"
#include "matrix.h"
#include "signals.h"
#include "terminal_guard.h"

#include <cstdio>
#include <iostream>
#include <memory>
#include <string_view>
#include <sys/ioctl.h>
#include <unistd.h>

namespace {

void print_help() {
	std::cout << "Usage: matrixrain [OPTIONS]\n\n"
              << "Options:\n"
              << "  -c, --color <COLOR>   Color choice (green, blue, cyan, red, purple, yellow)\n"
              << "  -h, --help            Show help\n\n"
              << "Control:\n"
			  << "  Space, p              Pause / Resume\n"
			  << "  +, -                  Increase / Decrease speed\n"
              << "  c                     Change color\n"
              << "  q, Esc                Exit\n";
}

}  // namespace

int main(int argc, char* argv[]) {
	std::string_view selected_color = "green";

	for (int i{1}; i < argc; ++i) {
		const std::string_view arg = argv[i];

		if (arg == "-h" || arg == "--help") {
			print_help();
			return 0;
		}

		if ((arg == "-c" || arg == "--color") && i + 1 < argc) {
			selected_color = argv[++i];

		} else {
			std::cerr << "Unknown argument: "  << arg << "\n"
					  << "Run 'matrixrain --help'\n";
			return 1;
		}
	}

	if (!sgnl::setup_signals()) {
		std::perror("sigaction");
		return 1;
	}

	struct winsize ws{};
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {
		std::perror("ioctl");
		return 1;
	}

	auto terminal = std::make_unique<TerminalGuard>(std::cout);
	auto matrix = std::make_unique<Matrix>(ws.ws_row, ws.ws_col);
	auto canvas = std::make_unique<Canvas>(*matrix, std::cout);

	if (!canvas->set_theme(selected_color)) {
		terminal.reset();
		std::cerr << "Unknown color: " << selected_color << "\n"
				  << "Available colors: green, blue, cyan, red, purple, yellow\n";
		return 1;
	}

	auto controller = std::make_unique<MatrixController>(*matrix, *canvas, *terminal);

	canvas->render();
	controller->run();

	return 0;	
}
