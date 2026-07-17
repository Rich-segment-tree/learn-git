#ifndef Rich_FRAC
#define Rich_FRAC

#include <cassert>
#include <iostream>


namespace Rich {
template<class T>
class Frac {
  private:
	using value_type = T;
	value_type a, b;
	constexpr value_type Gcd(value_type x, value_type y) const noexcept {
		for (; y; x %= y, std::swap(x, y)) {}
		return x < 0 ? -x : x;
	}
	constexpr value_type Lcm(value_type x, value_type y) const noexcept {
		return x / Gcd(x, y) * y;
	}
	constexpr void Reduce() noexcept {
		value_type gcd = Gcd(a, b);
		a /= gcd; b /= gcd;
		if (b < 0) a = -a, b = -b;
	}

  public:
	constexpr Frac() noexcept : a(0), b(1) {}
	constexpr Frac(value_type a_) noexcept : a(a_), b(1) {}
	constexpr Frac(value_type a_, value_type b_) noexcept : a(a_), b(b_) { Reduce(); }

	constexpr Frac operator + (const Frac &oth) const noexcept {
		value_type l = Lcm(b, oth.b);
		value_type na = a * (l / b) + oth.a * (l / oth.b);
		return Frac(na, l);
	}
	constexpr Frac operator - (const Frac &oth) const noexcept {
		value_type l = Lcm(b, oth.b);
		value_type na = a * (l / b) - oth.a * (l / oth.b);
		return Frac(na, l);
	}
	constexpr Frac operator * (const Frac &oth) const noexcept { return Frac(a * oth.a, b * oth.b); }
	constexpr Frac operator / (const Frac &oth) const noexcept { return Frac(a * oth.b, b * oth.a); }

	constexpr Frac &operator += (const Frac &oth) noexcept { return *this = *this + oth; }
	constexpr Frac &operator -= (const Frac &oth) noexcept { return *this = *this - oth; }
	constexpr Frac &operator *= (const Frac &oth) noexcept { return *this = *this * oth; }
	constexpr Frac &operator /= (const Frac &oth) noexcept { return *this = *this / oth; }

	friend constexpr Frac operator + (value_type x, const Frac &y) noexcept { return Frac(x) + y; }
	friend constexpr Frac operator - (value_type x, const Frac &y) noexcept { return Frac(x) - y; }
	friend constexpr Frac operator * (value_type x, const Frac &y) noexcept { return Frac(x) * y; }
	friend constexpr Frac operator / (value_type x, const Frac &y) noexcept { return Frac(x) / y; }

	constexpr bool operator == (const Frac &oth) const noexcept { return a == oth.a && b == oth.b; }
	constexpr bool operator != (const Frac &oth) const noexcept { return !(*this == oth); }
	constexpr bool operator < (const Frac &oth) const noexcept { return a * oth.b < oth.a * b; }
	constexpr bool operator > (const Frac &oth) const noexcept { return oth < *this; }
	constexpr bool operator <= (const Frac &oth) const noexcept { return !(*this > oth); }
	constexpr bool operator >= (const Frac &oth) const noexcept { return !(*this < oth); }

	friend std::istream &operator >> (std::istream &is, Frac &f) {
		is >> f.a;
		if (is.peek() == '/') {
			char ch;
			is >> ch >> f.b;
			f.Reduce();
		}
		else f.b = 1;
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Frac f) {
		if (f.b == 1) os << f.a;
		else os << f.a << '/' << f.b;
		return os;
	}
};
}  // namespace Rich

#endif // Rich_FRAC
