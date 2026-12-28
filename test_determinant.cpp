#include "part5_determinant.h"

int main() {
    Matrix a(2, 2);
    a.set(0, 0, Complex(1, 0));  a.set(0, 1, Complex(2, 0));
    a.set(1, 0, Complex(3, 0));  a.set(1, 1, Complex(4, 0));
    determinant(a).print();  cout << "\n";          // -2

    Matrix b(2, 2);                                 // [i 0;0 i]
    b.set(0, 0, Complex(0, 1));  b.set(1, 1, Complex(0, 1));
    determinant(b).print();  cout << "\n";          // -1

    Matrix c(2, 2);                                 // [1 2;2 4]
    c.set(0, 0, Complex(1, 0));  c.set(0, 1, Complex(2, 0));
    c.set(1, 0, Complex(2, 0));  c.set(1, 1, Complex(4, 0));
    determinant(c).print();  cout << "\n";          // 0
    return 0;
}
