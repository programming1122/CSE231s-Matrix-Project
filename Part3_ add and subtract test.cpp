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


// ===== Part 2: printing and checks =====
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

bool sameSize(const Matrix& a, const Matrix& b) {
    return a.isOk() && b.isOk()
        && a.getRows() == b.getRows() && a.getCols() == b.getCols();
}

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


// ----- test main -----
int main() {
    Matrix a(2, 2);
    a.set(0, 0, Complex(1, 0));  a.set(0, 1, Complex(2, 0));
    a.set(1, 0, Complex(3, 0));  a.set(1, 1, Complex(4, 0));
    Matrix b(2, 3);

    printMatrix(add(a, a));            // [2 4;6 8]
    printMatrix(subtract(a, a));       // [0 0;0 0]
    printMatrix(transpose(a));         // [1 3;2 4]
    printMatrix(transpose(b));         // [0 0;0 0;0 0]
    printMatrix(add(a, b));            // ERROR: sizes not equal
    return 0;
}
