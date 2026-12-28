#pragma once
#include "part2_printing.h"

// ===== Part 5: determinant =====
// makes the matrix upper triangular, then multiplies the diagonal
// values smaller than this are treated as zero (float rounding)
float zeroLimit(const Matrix& m) {
    float big = 0;
    for (int i = 0; i < m.getRows(); i++)
        for (int j = 0; j < m.getCols(); j++)
            if (m.get(i, j).absValue() > big) big = m.get(i, j).absValue();
    return big * m.getRows() * 1.2e-7;
}

Complex determinant(Matrix m) {                // by value: works on a copy
    if (!isSquare(m)) return Complex();        // main checks this first
    int n = m.getRows();
    Complex det(1, 0);
    float limit = zeroLimit(m);
    for (int col = 0; col < n; col++) {
        int best = col;
        for (int i = col + 1; i < n; i++)
            if (m.get(i, col).absValue() > m.get(best, col).absValue())
                best = i;
        if (m.get(best, col).absValue() <= limit) return Complex();
        if (best != col) {                     // swapping rows flips the sign
            for (int j = 0; j < n; j++) {
                Complex temp = m.get(col, j);
                m.set(col, j, m.get(best, j));
                m.set(best, j, temp);
            }
            det = det.multiply(Complex(-1, 0));
        }
        det = det.multiply(m.get(col, col));
        for (int i = col + 1; i < n; i++) {
            Complex f = m.get(i, col).divide(m.get(col, col));
            for (int j = col; j < n; j++)
                m.set(i, j, m.get(i, j).subtract(f.multiply(m.get(col, j))));
        }
    }
    return det;
}
