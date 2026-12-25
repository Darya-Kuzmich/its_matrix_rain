#pragma once

#include "observer.h"

#include <string_view>
#include <vector>

struct Drop {
	int y = 0;
	int length = 20;
	int speed = 1;
	int tick = 0;
};

struct State{
	int rows = 0;
	int cols = 0;
	std::vector<std::vector<std::string_view>> grid{};
	std::vector<Drop> drops{};
};

class Matrix {
public:
    Matrix(int rows, int cols);

    void resize(int rows, int cols);
    void update();

    void add_observer(IObserver* observer) const;
    void remove_observer(const IObserver* observer) const;

    [[nodiscard]] const State& get_state() const noexcept;

private:
    mutable std::vector<IObserver*> observers_;
    State state_;

    void notify_observers() const;
    void reset_drop(Drop& d, bool initial);
};
