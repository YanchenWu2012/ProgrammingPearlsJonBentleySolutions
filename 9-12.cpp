#include <iostream>

double evaluatePolynomial(const double a[], int n, double x) {
    double y = a[n];
    for (int i = n - 1; i >= 0; --i) {
        y = y * x + a[i];
    }
    return y;
}

int main() {
    const double coefficients[] = { 2.0, 3.0, 4.0 };
    int degree = 2;
    double x = 5.0;

    double result = evaluatePolynomial(coefficients, degree, x);

    std::cout << "P(" << x << ") = " << result << std::endl;

    return 0;
}
