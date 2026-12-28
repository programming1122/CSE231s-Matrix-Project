#pragma once
#include "part2_printing.h"

// ===== Part 3: add, subtract, transpose =====
Matrix add(const Matrix& a, const Matrix& b) {
    if (!sameSize(a, b)) return Matrix();
    Matrix r(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            r.set(i, j, a.get(i, j).add(b.get(i, j)));
    return r;
}

Matrix subtract(const Matrix& a, const Matrix& b) {
    if (!sameSize(a, b)) return Matrix();
    Matrix r(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            r.set(i, j, a.get(i, j).subtract(b.get(i, j)));
    return r;
}

Matrix transpose(const Matrix& a) {
    if (!a.isOk()) return Matrix();
    Matrix r(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            r.set(j, i, a.get(i, j));
    return r;
}
