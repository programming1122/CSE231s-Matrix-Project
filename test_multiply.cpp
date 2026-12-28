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

// ----- temporary copies of part 2 (delete when you merge) -----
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

// ----- test main -----
// makes a 2 x 2 matrix [x y;z w]
Matrix make2x2(float x, float y, float z, float w) {
    Matrix m(2, 2);
    m.set(0, 0, Complex(x, 0));  m.set(0, 1, Complex(y, 0));
    m.set(1, 0, Complex(z, 0));  m.set(1, 1, Complex(w, 0));
    return m;
}

int main() {
    Matrix a = make2x2(1, 2, 3, 4);
    Matrix b = make2x2(5, 6, 7, 8);

    printMatrix(multiply(a, b));        // [19 22;43 50]
    printMatrix(power(a, 2));           // [7 10;15 22]
    printMatrix(power(a, 1));           // [1 2;3 4]

    Matrix c(1, 1);
    c.set(0, 0, Complex(0, 1));         // i
    printMatrix(power(c, 2));           // [-1]

    Matrix d(2, 3);
    printMatrix(multiply(d, d));        // ERROR: sizes do not match
    printMatrix(power(d, 2));           // ERROR: not square
    printMatrix(power(a, 0));           // ERROR: power not positive
    return 0;
}
