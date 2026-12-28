#pragma once
#include "shared.h"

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
