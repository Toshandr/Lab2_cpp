#include "Angle.h"
#define PI 3.14159265358979323846
#define EPS 1e-9
#define IS_EQUAL(a, b) (std::fabs((a) - (b)) < EPS)

Angle::~Angle()
{
	
	if (deg) delete deg;
	if (min) delete min;  //1deg = 60 min
		delete sec;
	
}

Angle& Angle::operator=(const Angle& other)
{
	if (this != &other) {
		*deg = *other.deg;
		*min = *other.min;
		*sec = *other.sec;
	}
	return *this;
}

Angle& Angle::operator=(Angle&& other) noexcept
{
	if (this != &other) {
		delete deg;
		delete min;
		delete sec;
		deg = other.deg;
		min = other.min;
		sec = other.sec;
		other.deg = nullptr;
		other.min = nullptr;
		other.sec = nullptr;
	}
	return *this;
}

Angle Angle::operator+(const Angle& other)
{
	Angle res(*this);
	*res.deg += *other.deg;
	*res.min += *other.min;
	*res.sec += *other.sec;
	res.normalize();
	return res;
}

Angle Angle::operator-(const Angle& other)
{
	Angle res(*this);
	*res.deg -= *other.deg;
	*res.min -= *other.min;
	*res.sec -= *other.sec;
	res.normalize();
	return res;
}

Angle Angle::operator*(double scalar)
{
	Angle res(*this);
	int totalSec = (*res.deg * 3600 + *res.min * 60 + *res.sec) * scalar;
	totalSec %= (360 * 3600);
	if (totalSec < 0) totalSec += 360 * 3600;
	*res.deg = totalSec / 3600;
	totalSec %= 3600;
	*res.min = totalSec / 60;
	*res.sec = totalSec % 60;
	return res;
}

Angle Angle::operator/(double scalar)
{
	Angle res(*this);
	int totalSec = (*res.deg * 3600 + *res.min * 60 + *res.sec) / scalar;
	totalSec %= (360 * 3600);
	if (totalSec < 0) totalSec += 360 * 3600;
	*res.deg = totalSec / 3600;
	totalSec %= 3600;
	*res.min = totalSec / 60;
	*res.sec = totalSec % 60;
	return res;
}

bool Angle::operator==(const Angle& other)
{
	{
		return *deg == *other.deg && *min == *other.min && *sec == *other.sec;
	}
}

bool Angle::operator!=(const Angle& other)
{
	return !(*this == other);
}

bool Angle::operator<(const Angle& other)
{
	int val1 = *deg * 3600 + *min * 60 + *sec; //на будущее работа с int БЫСТРЕЕ чем с double
	int val2 = *other.deg * 3600 + *other.min * 60.0 + *other.sec;
	return val1 < val2;
}

double Angle::toRadians()
{
	double totalDeg = *deg + *min / 60.0 + *sec / 3600.0;
	return totalDeg * PI / 180.0;
}

double Angle::getSin()
{
	return sin(toRadians());
}

double Angle::getCos()
{
	return cos(toRadians());
}

Angle::Angle(const Angle& clone)
{
	deg = new int(*clone.deg);
	min = new int(*clone.min);
	sec = new int(*clone.sec);
}

Angle::Angle(Angle&& other) noexcept
{
	deg = other.deg;
	min = other.min;
	sec = other.sec;
	other.deg = nullptr;
	other.min = nullptr;
	other.sec = nullptr;
}

void Angle::normalize() {
	int totalSec = *deg * 3600 + *min * 60 + *sec;
	totalSec %= (360 * 3600);
	if (totalSec < 0) totalSec += 360 * 3600;
	*deg = totalSec / 3600;
	totalSec %= 3600;
	*min = totalSec / 60;
	*sec = totalSec % 60;
}

Angle::Angle()
{
	deg = new int(0);
	min = new int(0);
	sec = new int(0);
}

Angle::Angle(int d, int m, int s)
{
	deg = new int(d);
	min = new int(m);
	sec = new int(s);
	normalize();
}

std::ostream& operator<<(std::ostream& os, const Angle& ang) {
	os << *ang.deg << " " << *ang.min << " " << *ang.sec << "\"";
	return os;
}

std::istream& operator>>(std::istream& is, Angle& ang)
{
	int _deg, _min, _sec;
	is >> _deg >> _min >> _sec;
	*ang.deg = _deg;
	*ang.min = _min;
	*ang.sec = _sec;
	ang.normalize();
	return is;
}