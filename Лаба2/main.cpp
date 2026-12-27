#include<iostream>
#include"Angle.h"

using namespace std;

int main()
{
    system("chcp 65001 > nul");
    
    Angle a(30, 20, 15);
    Angle b(40, 10, 30);

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a - b = " << a - b << endl;
    cout << "a * 2 = " << a * 2 << endl;
    cout << "b / 2 = " << b / 2 << endl;
    cout << "a == b: " << (a == b) << endl;
    cout << "a != b: " << (a != b) << endl;
    cout << "a < b:  " << (a < b) << endl;
    Angle copy(a);
    cout << "Копия a: " << copy << endl;
    cout << "a в радианах: " << a.toRadians() << endl;
    cout << "sin(a): " << a.getSin() << endl;
    cout << "cos(a): " << a.getCos() << endl;
    cout << "Введите угол (градусы минуты секунды): ";
    cin >> a;
    cout << "Введённый угол: " << a << endl;
    return 0;
}