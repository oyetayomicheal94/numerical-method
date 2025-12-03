#include <iostream>
#include <iomanip>
#include <cmath>
#include <functional>

using namespace std;

// Function prototypes
double bisectionMethod(function<double(double)> f, double a, double b, double tolerance, int maxIterations);
double newtonRaphsonMethod(function<double(double)> f, function<double(double)> df, double x0, double tolerance, int maxIterations);
double successiveApproximationMethod(function<double(double)> g, double x0, double tolerance, int maxIterations);
void printBisectionTable(int iter, double a, double b, double c, double f_a, double f_c, double error);
void printNewtonTable(int iter, double x, double f_x, double df_x, double error);
void printSuccessiveTable(int iter, double x_old, double x_new, double error);

int main()
{
    cout << "============================================\n";
    cout << "     NUMERICAL METHODS IMPLEMENTATION\n";
    cout << "============================================\n\n";

    // Define the function and its derivative for demonstration
    // Using f(x) = x^3 - 2x - 5 = 0 (Root ≈ 2.09455)
    auto f = [](double x) -> double
    {
        return x * x * x - 2 * x - 5;
    };

    auto df = [](double x) -> double
    {
        return 3 * x * x - 2;
    };

    // For successive approximation: g(x) = (2x + 5)^(1/3)
    auto g = [](double x) -> double
    {
        return cbrt(2 * x + 5);
    };

    // Parameters
    double tolerance = 1e-6;
    int maxIterations = 50;

    cout << "FUNCTION: f(x) = x^3 - 2x - 5\n";
    cout << "TOLERANCE: " << tolerance << "\n";
    cout << "MAX ITERATIONS: " << maxIterations << "\n\n";

    // 1. BISECTION METHOD
    cout << "============================================\n";
    cout << "           BISECTION METHOD\n";
    cout << "============================================\n";
    cout << "Initial interval: [2, 3]\n\n";

    cout << setw(5) << "Iter"
         << setw(12) << "a"
         << setw(12) << "b"
         << setw(12) << "c"
         << setw(12) << "f(a)"
         << setw(12) << "f(c)"
         << setw(12) << "Error" << endl;
    cout << string(77, '-') << endl;

    double root1 = bisectionMethod(f, 2.0, 3.0, tolerance, maxIterations);
    cout << "\nBisection Root: " << fixed << setprecision(8) << root1 << "\n\n\n";

    // 2. NEWTON-RAPHSON METHOD
    cout << "============================================\n";
    cout << "        NEWTON-RAPHSON METHOD\n";
    cout << "============================================\n";
    cout << "Initial guess: x0 = 2.0\n\n";

    cout << setw(5) << "Iter"
         << setw(12) << "x"
         << setw(12) << "f(x)"
         << setw(12) << "f'(x)"
         << setw(12) << "Error" << endl;
    cout << string(53, '-') << endl;

    double root2 = newtonRaphsonMethod(f, df, 2.0, tolerance, maxIterations);
    cout << "\nNewton-Raphson Root: " << fixed << setprecision(8) << root2 << "\n\n\n";

    // 3. SUCCESSIVE APPROXIMATION METHOD
    cout << "============================================\n";
    cout << "    SUCCESSIVE APPROXIMATION METHOD\n";
    cout << "============================================\n";
    cout << "Initial guess: x0 = 2.0\n";
    cout << "g(x) = (2x + 5)^(1/3)\n\n";

    cout << setw(5) << "Iter"
         << setw(12) << "x_old"
         << setw(12) << "x_new"
         << setw(12) << "Error" << endl;
    cout << string(41, '-') << endl;

    double root3 = successiveApproximationMethod(g, 2.0, tolerance, maxIterations);
    cout << "\nSuccessive Approximation Root: " << fixed << setprecision(8) << root3 << "\n\n";

    cout << "============================================\n";
    cout << "All methods completed successfully!\n";

    return 0;
}

// BISECTION METHOD IMPLEMENTATION
double bisectionMethod(function<double(double)> f, double a, double b, double tolerance, int maxIterations)
{
    if (f(a) * f(b) >= 0)
    {
        cout << "Error: f(a) and f(b) must have opposite signs for bisection method.\n";
        return NAN;
    }

    double c = a;
    int iteration = 0;

    while ((b - a) >= tolerance && iteration < maxIterations)
    {
        // Find midpoint
        c = (a + b) / 2.0;

        // Calculate function values
        double f_a = f(a);
        double f_c = f(c);

        // Calculate error
        double error = (b - a) / 2.0;

        // Print table row
        printBisectionTable(iteration + 1, a, b, c, f_a, f_c, error);

        // Check if midpoint is root
        if (f_c == 0.0)
        {
            break;
        }

        // Decide the side to repeat the steps
        if (f_c * f_a < 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }

        iteration++;
    }

    return c;
}

// NEWTON-RAPHSON METHOD IMPLEMENTATION
double newtonRaphsonMethod(function<double(double)> f, function<double(double)> df, double x0, double tolerance, int maxIterations)
{
    double x = x0;
    int iteration = 0;
    double error = tolerance + 1; // Initialize error to be greater than tolerance

    while (error > tolerance && iteration < maxIterations)
    {
        double f_x = f(x);
        double df_x = df(x);

        if (df_x == 0)
        {
            cout << "Error: Derivative is zero. Cannot continue.\n";
            return NAN;
        }

        // Calculate new approximation
        double x_new = x - f_x / df_x;

        // Calculate error
        error = fabs(x_new - x);

        // Print table row
        printNewtonTable(iteration + 1, x, f_x, df_x, error);

        // Update x
        x = x_new;
        iteration++;
    }

    return x;
}

// SUCCESSIVE APPROXIMATION METHOD IMPLEMENTATION
double successiveApproximationMethod(function<double(double)> g, double x0, double tolerance, int maxIterations)
{
    double x_old = x0;
    int iteration = 0;
    double error = tolerance + 1; // Initialize error to be greater than tolerance

    while (error > tolerance && iteration < maxIterations)
    {
        // Calculate new approximation
        double x_new = g(x_old);

        // Calculate error
        error = fabs(x_new - x_old);

        // Print table row
        printSuccessiveTable(iteration + 1, x_old, x_new, error);

        // Update for next iteration
        x_old = x_new;
        iteration++;
    }

    return x_old;
}

// TABLE PRINTING FUNCTIONS
void printBisectionTable(int iter, double a, double b, double c, double f_a, double f_c, double error)
{
    cout << setw(5) << iter
         << setw(12) << fixed << setprecision(6) << a
         << setw(12) << b
         << setw(12) << c
         << setw(12) << f_a
         << setw(12) << f_c
         << setw(12) << error << endl;
}

void printNewtonTable(int iter, double x, double f_x, double df_x, double error)
{
    cout << setw(5) << iter
         << setw(12) << fixed << setprecision(6) << x
         << setw(12) << f_x
         << setw(12) << df_x
         << setw(12) << error << endl;
}

void printSuccessiveTable(int iter, double x_old, double x_new, double error)
{
    cout << setw(5) << iter
         << setw(12) << fixed << setprecision(6) << x_old
         << setw(12) << x_new
         << setw(12) << error << endl;
}