#include <iostream>
using namespace std;

// t = 2^32, тобто зсув на 32 біти
const int SHIFT = 32;
const long long BASE = 1LL << SHIFT;

// Рекурсивне множення Карацуби
long long karatsuba(long long x, long long y) {
    if (x < BASE && y < BASE)
        return x * y;

    long long a1 = x >> SHIFT;
    long long a0 = x & (BASE - 1);
    long long b1 = y >> SHIFT;
    long long b0 = y & (BASE - 1);

    long long D0 = karatsuba(a0, b0);
    long long D1 = karatsuba(a1, b1);
    long long D2 = karatsuba(a1 + a0, b1 + b0);

    long long middle = D2 - D0 - D1;

    return (D1 << (2 * SHIFT)) + (middle << SHIFT) + D0;
}

// Множення комплексних чисел (a + ib)(c + id)
void multiplyComplex(long long a, long long b, long long c, long long d) {
    long long ac = karatsuba(a, c);
    long long bd = karatsuba(b, d);
    long long ad = karatsuba(a, d);
    long long bc = karatsuba(b, c);

    long long real = ac - bd;
    long long imag = ad + bc;

    cout << "r = " << real << endl;
    cout << "s = " << imag << endl;
}

int main() {
    long long a, b, c, d;
    cout << "a = ";
    cin >> a;
    cout << "b = ";
    cin >> b;
    cout << "c = ";
    cin >> c;
    cout << "d = ";
    cin >> d;

    multiplyComplex(a, b, c, d);
    return 0;
}