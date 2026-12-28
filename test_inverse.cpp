#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

const int MAX = 100;   // largest matrix is 100 x 100

// ===== Shared by the whole team: complex number =====
class Complex {
private:
    float re, im;
public:
    Complex() { re = 0; im = 0; }
    Complex(float r, float i) { re = r; im = i; }

    Complex add(const Complex& o) const { return Complex(re + o.re, im + o.im); }
    Complex subtract(const Complex& o) const { return Complex(re - o.re, im - o.im); }
    Complex multiply(const Complex& o) const {
        return Complex(re * o.re - im * o.im, re * o.im + im * o.re);
    }
    Complex divide(const Complex& o) const {   // o must not be zero
        float d = o.re * o.re + o.im * o.im;
        return Complex((re * o.re + im * o.im) / d, (im * o.re - re * o.im) / d);
    }
    float absValue() const { return sqrt(re * re + im * im); }
    bool isFiniteValue() const { return isfinite(re) && isfinite(im); }

    void print() const {
        float a = re, b = im;
        if (fabs(a) < 1e-6) a = 0;             // hide rounding noise and -0
        if (fabs(b) < 1e-6) b = 0;
        if (b == 0) cout << a;
        else if (a == 0) cout << b << "i";
        else if (b > 0) cout << a << "+" << b << "i";
        else cout << a << b << "i";
    }
};

// ===== Shared by the whole team: matrix =====
class Matrix {
private:
    int rows, cols;
    bool ok;                     // false means ERROR
    vector<Complex> data;        // rows * cols elements, row after row
public:
    Matrix() { rows = 0; cols = 0; ok = false; }
    Matrix(int r, int c) {
        rows = r; cols = c;
        ok = (r >= 1 && r <= MAX && c >= 1 && c <= MAX);
        if (ok) data.resize(r * c);
    }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    bool isOk() const { return ok; }
    Complex get(int i, int j) const { return data[i * cols + j]; }
    void set(int i, int j, Complex v) { data[i * cols + j] = v; }
};
// prints in the same format as the input: [1 2;3 4]
void printMatrix(const Matrix& m) {
    if (!m.isOk()) { cout << "ERROR\n"; return; }
    for (int i = 0; i < m.getRows(); i++)
        for (int j = 0; j < m.getCols(); j++)
            if (!m.get(i, j).isFiniteValue()) { cout << "ERROR\n"; return; }

    cout << "[";
    for (int i = 0; i < m.getRows(); i++) {
        if (i > 0) cout << ";";
        for (int j = 0; j < m.getCols(); j++) {
            if (j > 0) cout << " ";
            m.get(i, j).print();
        }
    }
    cout << "]\n";
}

bool isSquare(const Matrix& m) {
    return m.isOk() && m.getRows() == m.getCols();
}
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
float zeroLimit(const Matrix& m) {
    float big = 0;
    for (int i = 0; i < m.getRows(); i++)
        for (int j = 0; j < m.getCols(); j++)
            if (m.get(i, j).absValue() > big) big = m.get(i, j).absValue();
    return big * m.getRows() * 1.2e-7;
}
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
int main() {
    Matrix a(2, 2);
    a.set(0, 0, Complex(4, 0));  a.set(0, 1, Complex(7, 0));
    a.set(1, 0, Complex(2, 0));  a.set(1, 1, Complex(6, 0));

    printMatrix(inverse(a));           // [0.6 -0.7;-0.2 0.4]
    printMatrix(divide(a, a));         // [1 0;0 1]

    Matrix b(2, 2);                    // all zeros: no inverse
    printMatrix(inverse(b));           // ERROR
    printMatrix(divide(a, b));         // ERROR
    printMatrix(inverse(Matrix(2, 3)));    // ERROR: not square
    return 0;
}
