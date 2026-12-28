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

// ===== Part 3: main =====
// reads a positive integer; returns 0 if the text is not one
int parsePower(string s) {
    int len = s.length();
    if (len < 1 || len > 9) return 0;
    int n = 0;
    for (int k = 0; k < len; k++) {
        if (!isDigit(s[k])) return 0;
        n = n * 10 + (s[k] - '0');
    }
    return n;
}

int main() {
    cout << setprecision(7);
    string line;

    getline(cin, line);                        // first matrix
    Matrix a = parseMatrix(line);
    if (!a.isOk()) { cout << "ERROR\n"; return 0; }

    getline(cin, line);                        // operator
    string op = trim(line);

    if (op == "+" || op == "-" || op == "*" || op == "/") {
        getline(cin, line);                    // second matrix
        Matrix b = parseMatrix(line);
        if (!b.isOk()) { cout << "ERROR\n"; return 0; }
        if (op == "+") printMatrix(add(a, b));
        else if (op == "-") printMatrix(subtract(a, b));
        else if (op == "*") printMatrix(multiply(a, b));
        else printMatrix(divide(a, b));
    }
    else if (op == "^") {
        getline(cin, line);                    // the power x
        printMatrix(power(a, parsePower(trim(line))));
    }
    else if (op == "T") printMatrix(transpose(a));
    else if (op == "I") printMatrix(inverse(a));
    else if (op == "D") {
        if (!isSquare(a)) { cout << "ERROR\n"; return 0; }
        Complex d = determinant(a);
        if (!d.isFiniteValue()) { cout << "ERROR\n"; return 0; }
        d.print();
        cout << "\n";
    }
    else cout << "ERROR\n";
    return 0;
}

