#pragma once

struct Point {
    double x;
    double y;

    Point();
    Point(double a, double b);
};

bool operator==(const Point& a, const Point& b);
bool operator!=(const Point& a, const Point& b);

double Distance(const Point& a, const Point& b);