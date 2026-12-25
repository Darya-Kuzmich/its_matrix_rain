#include "config.h"
#include "controller.h"
#include "signals.h"

#include <chrono>
#include <sys/ioctl.h>
#include <thread>
#include <unistd.h>

MatrixController::MatrixController(Matrix& matrix, Canvas& canvas, const TerminalGuard& terminal)
: matrix_(matrix), canvas_(canvas), terminal_(terminal) {}

void MatrixController::run() const {
    struct winsize ws{};
    bool paused = false;
    auto delay = config::frame::default_delay;

    while (sgnl::g_running) {
        if (const auto key = terminal_.read_key(); key.has_value()) {
            if (*key == 'q' || *key == 'Q') {
                break;
            }
            if (*key == ' ' || *key == 'p' || *key == 'P') {
                paused = !paused;
            }
            if (*key == 'c' || *key == 'C') {
                canvas_.next_theme();
                canvas_.render();
            }
            if (*key == '+' || *key == '=') {
                delay = std::max(config::frame::min_delay, delay - config::frame::step);
            }
            if (*key == '-' || *key == '_') {
                delay = std::min(config::frame::max_delay, delay + config::frame::step);
            }
            if (*key == '\033') {
                if (!terminal_.read_key().has_value()) {
                    break;
                }
                while (terminal_.read_key().has_value()) {}
            }
        }

        if (sgnl::g_resized) {
            sgnl::g_resized = 0;

            if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != -1) {
                terminal_.clear();
                matrix_.resize(ws.ws_row, ws.ws_col);
            }
        }

        if (!paused) {
            matrix_.update();
        }

        std::this_thread::sleep_for(delay);
    }    
}
