#pragma once

#include "matrix.h"
#include "observer.h"

#include <cstddef>
#include <iosfwd>
#include <string>
#include <string_view>

class Canvas final : public IObserver {
public:
    Canvas(const Matrix& matrix, std::ostream& out);
    ~Canvas() override;

    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;

    void render() const override;

    bool set_theme(std::string_view theme_name);
    void next_theme();

private:
    const Matrix& matrix_;
    std::ostream& out_;
    std::size_t theme_idx_ = 0;

    static void set_color(std::string& frame,
                          std::string_view& current,
                          std::string_view target);
};
