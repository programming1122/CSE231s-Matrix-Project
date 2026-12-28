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
        // round to 4 decimals, like the project examples
        float a = round(re * 10000.0) / 10000.0;
        float b = round(im * 10000.0) / 10000.0;
        if (a == 0) a = 0;                     // turns -0 into 0
        if (b == 0) b = 0;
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


// ===== Part 1: reading =====
// Format: [10 2.13 3;-5 0 4]   complex numbers without spaces: [1+2i -i]
bool isDigit(char c) { return c >= '0' && c <= '9'; }

bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\r'; }

// removes spaces at the start and the end
string trim(string s) {
    int first = 0, last = (int)s.length() - 1;
    while (first <= last && isSpace(s[first])) first++;
    while (last >= first && isSpace(s[last])) last--;
    return s.substr(first, last - first + 1);
}

// converts text such as 3, -i, 2.5+4i to a Complex number
bool parseComplex(string s, Complex& z) {
    int n = s.length();
    if (n == 0) return false;
    float re = 0, im = 0;
    bool hasRe = false, hasIm = false;
    int i = 0;
    while (i < n) {
        float sign = 1;
        if (s[i] == '+' || s[i] == '-') {
            if (s[i] == '-') sign = -1;
            i++;
        }
        else if (i > 0) return false;   // missing + or -

        float value = 0, place = 1;
        int digits = 0;
        bool point = false;
        while (i < n && (isDigit(s[i]) || s[i] == '.')) {
            if (s[i] == '.') {
                if (point) return false;
                point = true;
            }
            else {
                value = value * 10 + (s[i] - '0');
                if (point) place = place * 10;
                digits++;
            }
            i++;
        }
        value = value / place;

        if (i < n && s[i] == 'i') {
            if (hasIm || (digits == 0 && point)) return false;
            if (digits == 0) value = 1;              // "i" means 1i
            im = sign * value;
            hasIm = true;
            i++;
        }
        else {
            if (hasRe || digits == 0) return false;
            re = sign * value;
            hasRe = true;
        }
    }
    z = Complex(re, im);
    return z.isFiniteValue();
}

Matrix parseMatrix(string text) {
    Matrix error;
    string s = trim(text);
    int n = s.length();
    if (n < 3 || s[0] != '[' || s[n - 1] != ']') return error;

    vector<Complex> values;
    int row = 0, col = 0, cols = 0;
    string item = "";
    for (int i = 1; i < n; i++) {
        char c = s[i];
        bool endRow = (c == ';' || i == n - 1);
        if (isSpace(c) || endRow) {
            if (item != "") {                     // end of a number
                Complex z;
                if (col >= MAX || !parseComplex(item, z)) return error;
                values.push_back(z);
                col++;
                item = "";
            }
            if (endRow) {
                if (col == 0 || row >= MAX) return error;     // empty row
                if (row == 0) cols = col;
                else if (col != cols) return error;
                row++;
                col = 0;
            }
        }
        else item = item + s.substr(i, 1);
    }

    Matrix m(row, cols);
    for (int i = 0; i < row; i++)
        for (int j = 0; j < cols; j++)
            m.set(i, j, values[i * cols + j]);
    return m;
}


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


int main() {
    printMatrix(parseMatrix("[1 2;3 4]"));              // [1 2;3 4]
    printMatrix(parseMatrix("[10 2.13 3;-5 0 4]"));     // [10 2.13 3;-5 0 4]
    printMatrix(parseMatrix("[1+2i -i;3.5 4i]"));       // [1+2i -1i;3.5 4i]
    printMatrix(parseMatrix("[1 2;3]"));                // ERROR: rows not equal
    printMatrix(parseMatrix("[1 a]"));                  // ERROR: strange letter
    printMatrix(parseMatrix("[1 2"));                   // ERROR: missing bracket
    return 0;
}
