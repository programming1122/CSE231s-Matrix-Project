#pragma once
#include "part2_printing.h"

// ===== Part 4: multiply and power =====
Matrix multiply(const Matrix& a, const Matrix& b) {
    // columns of a must equal rows of b
    if (!a.isOk() || !b.isOk() || a.getCols() != b.getRows())
        return Matrix();                       // ERROR

    Matrix r(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < b.getCols(); j++) {
            Complex sum;                       // starts at 0
            for (int k = 0; k < a.getCols(); k++)
                sum = sum.add(a.get(i, k).multiply(b.get(k, j)));
            r.set(i, j, sum);
        }
    }
    return r;
}

Matrix power(const Matrix& a, int n) {
    // only square matrices, and n = 1, 2, 3, ...
    if (!isSquare(a) || n < 1)
        return Matrix();                       // ERROR

    Matrix r = a;                              // a^1
    Matrix base = a;
    n = n - 1;
    while (n > 0) {                            // fast even if n is very large
        if (n % 2 == 1) r = multiply(r, base);
        n = n / 2;
        if (n > 0) base = multiply(base, base);
    }
    return r;
}
