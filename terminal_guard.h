#pragma once

#include <iosfwd>
#include <optional>
#include <termios.h>

class TerminalGuard {
public:
    explicit TerminalGuard(std::ostream& out);
    ~TerminalGuard();

    TerminalGuard(const TerminalGuard&) = delete;
    TerminalGuard& operator=(const TerminalGuard&) = delete;

    void clear() const;
    [[nodiscard]] std::optional<char> read_key() const;

private:
    std::ostream& out_;
    struct termios orig_termios_{};
    bool termios_saved_ = false;
};
