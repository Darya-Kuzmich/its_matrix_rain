#include "config.h"
#include "terminal_guard.h"

#include <ostream>
#include <sys/select.h>
#include <unistd.h>

TerminalGuard::TerminalGuard(std::ostream& out) : out_(out) {
    if (tcgetattr(STDIN_FILENO, &orig_termios_) == 0) {
        termios_saved_ = true;

        struct termios raw = orig_termios_;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;

        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    out_ << config::commands::screen_buff 
    << config::commands::hide_cursor 
    << config::commands::clear_screen 
    << std::flush;
}

TerminalGuard::~TerminalGuard() {
    if (termios_saved_) {
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios_);
    }

    out_ << config::color::reset 
    << config::commands::show_cursor 
    << config::commands::original_screen 
    << std::flush;		
}

void TerminalGuard::clear() const {
    out_ << config::commands::clear_screen << std::flush;
}

std::optional<char> TerminalGuard::read_key() const {
    char ch = 0;
    const ssize_t bytes_read = ::read(STDIN_FILENO, &ch, 1);

    if (bytes_read == 1) {
        return ch;
    }

    return std::nullopt;
}
