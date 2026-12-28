#pragma once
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
