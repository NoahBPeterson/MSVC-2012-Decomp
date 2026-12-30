// Virtual functions.
#include "program.h"

namespace {
struct Circle : Shape {
    double r;
    Circle(double r) : r(r) {}
    double area() const { return 3.14159265358979 * r * r; }
    int id() const { return 1; }
};
struct Rectangle : Shape {
    double a, b;
    Rectangle(double a, double b) : a(a), b(b) {}
    double area() const { return a * b; }
    int id() const { return 2; }
};
struct Triangle : Rectangle {
    Triangle(double a, double b) : Rectangle(a, b) {}
    double area() const { return Rectangle::area() / 2; }
};
}

Shape *make(int kind, double a, double b)
{
    g_calls++;
    switch (kind) {
    case 0: return new Circle(a);
    case 1: return new Rectangle(a, b);
    case 2: return new Triangle(b, a);
    case 3: return new Circle(b);
    default: return new Rectangle(b, b);
    }
}
