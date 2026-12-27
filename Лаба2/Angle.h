#pragma once
#include<iostream>
#include<cmath>

class Angle {
    int* deg;
    int* min;
    int* sec;
    void normalize();
public:
    Angle();
    Angle(int d, int m, int s);
    Angle(const Angle& other);
    Angle(Angle&& other) noexcept;
    ~Angle();

    Angle& operator=(const Angle& other);
    Angle& operator=(Angle&& other) noexcept;
    Angle operator+(const Angle& other);
    Angle operator-(const Angle& other);
    Angle operator*(double scalar);
    Angle operator/(double scalar);

    bool operator==(const Angle& other);
    bool operator!=(const Angle& other);
    bool operator<(const Angle& other);

    double toRadians();
    double getSin();
    double getCos();

    friend std::ostream& operator<<(std::ostream& os, const Angle& ang);
    friend std::istream& operator>>(std::istream& is, Angle& ang);
};

