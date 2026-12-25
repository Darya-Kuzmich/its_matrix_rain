#include "config.h"
#include "matrix.h"
#include "random_utils.h"

Matrix::Matrix(int rows, int cols) {
    resize(rows, cols);
}

void Matrix::resize(int rows, int cols) {
    state_.rows = std::max(1, rows);
    state_.cols = std::max(1, cols);

    state_.grid.assign(state_.rows, std::vector<std::string_view>(state_.cols, " "));

    for (int r = 0; r < state_.rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            state_.grid[r][c] = utils::get_random_glyph();
        }
    }

    state_.drops.resize(state_.cols);

    for (int c = 0; c < state_.cols; c += 2) {
        reset_drop(state_.drops[c], true);
    }

    notify_observers();
}

void Matrix::update() {
    for (int c = 0; c < state_.cols; c += 2) {
        Drop& d = state_.drops[c];
        ++d.tick;

        if (d.tick >= d.speed) {
            d.tick = 0;
            ++d.y;

            if (d.y >= 0 && d.y < state_.rows) {
                state_.grid[d.y][c] = utils::get_random_glyph();
            }

            if (d.y - d.length > state_.rows) {
                reset_drop(d, false);
            }
        }

        int tail_start = std::max(0, d.y - d.length);
        int tail_end = std::min(state_.rows - 1, d.y - 1);

        if (tail_start <= tail_end && utils::rand_int(1, 100) <= 5) {
            int rand_r = utils::rand_int(tail_start, tail_end);
            state_.grid[rand_r][c] = utils::get_random_glyph();
        }
    }

    notify_observers();
}

void Matrix::add_observer(IObserver* observer) const {
    if (observer != nullptr) {
        observers_.push_back(observer);
    }
}

void Matrix::remove_observer(const IObserver* observer) const {
    std::erase(observers_, observer);
}

const State& Matrix::get_state() const noexcept {
    return state_;
}

void Matrix::notify_observers() const {
    for (const auto* observer : observers_) {
        observer->render();
    }
}

void Matrix::reset_drop(Drop& d, bool initial) {
    d.y = initial ? utils::rand_int(-state_.rows, state_.rows)
                  : utils::rand_int(-state_.rows / 2, -1);
    d.length = utils::rand_int(std::max(4, state_.rows / 4), 
                                std::max(8, (state_.rows * 3) / 4));
    d.speed = utils::rand_int(config::speed::high, config::speed::low);
    d.tick = 0;
}
