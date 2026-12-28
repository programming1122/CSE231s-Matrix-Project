#pragma once
#include "part4_multiply_power.h"
#include "part5_determinant.h"

// ===== Part 6: inverse and divide =====
// Gauss-Jordan: turn m into identity and do the same steps on inv
Matrix inverse(Matrix m) {
    if (!isSquare(m)) return Matrix();
    int n = m.getRows();
    Matrix inv(n, n);
    for (int i = 0; i < n; i++)
        inv.set(i, i, Complex(1, 0));

    float limit = zeroLimit(m);
    for (int col = 0; col < n; col++) {
        int best = col;
        for (int i = col + 1; i < n; i++)
            if (m.get(i, col).absValue() > m.get(best, col).absValue())
                best = i;
        if (m.get(best, col).absValue() <= limit) return Matrix();   // no inverse
        for (int j = 0; j < n; j++) {
            Complex temp = m.get(col, j);
            m.set(col, j, m.get(best, j));
            m.set(best, j, temp);
            temp = inv.get(col, j);
            inv.set(col, j, inv.get(best, j));
            inv.set(best, j, temp);
        }
        Complex pivot = m.get(col, col);
        for (int j = 0; j < n; j++) {
            m.set(col, j, m.get(col, j).divide(pivot));
            inv.set(col, j, inv.get(col, j).divide(pivot));
        }
        for (int i = 0; i < n; i++) {
            if (i == col) continue;
            Complex f = m.get(i, col);
            for (int j = 0; j < n; j++) {
                m.set(i, j, m.get(i, j).subtract(f.multiply(m.get(col, j))));
                inv.set(i, j, inv.get(i, j).subtract(f.multiply(inv.get(col, j))));
            }
        }
    }
    return inv;
}

Matrix divide(const Matrix& a, const Matrix& b) {   // a * inverse(b)
    return multiply(a, inverse(b));
}
