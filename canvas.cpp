#include "canvas.h"
#include "config.h"

#include <ostream>

Canvas::Canvas(const Matrix& matrix, std::ostream& out) 
: matrix_(matrix), out_(out) {
    matrix_.add_observer(this);
}

Canvas::~Canvas() {
    matrix_.remove_observer(this);
}

void Canvas::render() const {
    const State& state = matrix_.get_state();
    const auto& theme = config::color::themes[theme_idx_];

    std::string_view current_color = "";
    
    std::string frame;
    frame.reserve(static_cast<std::size_t>(state.rows) * state.cols * 8 + 64);
    frame += config::commands::top_left;

    for (int r{0}; r < state.rows; ++r) {
        for (int c{0}; c < state.cols; ++c) {
            if (c % 2 != 0) {
                frame += ' ';
                continue;
            }

            const Drop& d = state.drops[c];
            int dist_from_head = d.y - r;

            if (dist_from_head == 0) {
                set_color(frame, current_color, theme.head);
                frame += state.grid[r][c];

            } else if (dist_from_head > 0 && dist_from_head <= d.length) {
                if (dist_from_head <= d.length / 3) {
                    set_color(frame, current_color, theme.body);

                } else {
                    set_color(frame, current_color, theme.tail);
                }
                frame += state.grid[r][c];

            } else {
                frame += ' ';
            }
        }
    }

    frame += config::color::reset;
    out_ << frame << std::flush;
}

bool Canvas::set_theme(std::string_view theme_name) {
    for (std::size_t i{0}; i < config::color::themes.size(); ++i) {
        if (config::color::themes[i].name == theme_name) {
            theme_idx_ = i;
            return true;
        }
    }

    return false;
}

void Canvas::next_theme() {
    theme_idx_ = (theme_idx_ + 1) % config::color::themes.size();
}

void Canvas::set_color(std::string& frame,
                       std::string_view& current,
                       std::string_view target) {
    if (current != target) {
        frame += target;
        current = target;
    }
}
