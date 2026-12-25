#pragma once

#include "canvas.h"
#include "matrix.h"
#include "terminal_guard.h"

class MatrixController {
public:
    MatrixController(Matrix& matrix, Canvas& canvas, const TerminalGuard& terminal);
    void run() const;

private:
    Matrix& matrix_;
    Canvas& canvas_;
    const TerminalGuard& terminal_;
};
