#ifndef RICH_COMPLEX
#define RICH_COMPLEX

#include <cmath>
#include <cassert>

namespace Rich {
template <class T>
class Complex {
	T re, im;
  public:
	constexpr Complex() noexcept : re(0), im(0) {}
	constexpr Complex(T re_, T im_) noexcept : re(re_), im(im_) {}
	constexpr Complex &operator = (const Complex &oth) noexcept { re = oth.re; im = oth.im; return *this; }
	constexpr Complex operator - () const noexcept { return Complex(-re, -im); }

	constexpr Complex operator + (const Complex &oth) const noexcept { return Complex(re + oth.re, im + oth.im); }
	constexpr Complex operator - (const Complex &oth) const noexcept { return Complex(re - oth.re, im - oth.im); }
	constexpr Complex operator * (const Complex &oth) const noexcept { return Complex(re * oth.re - im * oth.im, re * oth.im + im * oth.re); }
	constexpr Complex operator / (const Complex &oth) const noexcept { T norm2 = oth.Abs2(); assert(norm2 != 0); return Complex((re * oth.re + im * oth.im) / norm2, (im * oth.re - re * oth.im) / norm2); }
	constexpr Complex operator * (T k) const noexcept { return Complex(re * k, im * k); }
	friend constexpr Complex operator * (T k, const Complex &c) noexcept { return Complex(c.re * k, c.im * k); }
	constexpr Complex operator / (T k) const noexcept { return Complex(re / k, im / k); }
	Complex &operator += (const Complex &oth) noexcept { return *this = *this + oth; }
	Complex &operator -= (const Complex &oth) noexcept { return *this = *this - oth; }
	Complex &operator *= (const Complex &oth) noexcept { return *this = *this * oth; }
	Complex &operator /= (const Complex &oth) noexcept { return *this = *this / oth; }
	Complex &operator *= (T k) noexcept { re *= k; im *= k; return *this; }
	Complex &operator /= (T k) noexcept { re /= k; im /= k; return *this; }

	constexpr bool operator == (const Complex &oth) const noexcept { return re == oth.re && im == oth.im; }
	constexpr bool operator != (const Complex &oth) const noexcept { return !(*this == oth); }

	constexpr double Abs() const noexcept { return sqrt(re * re + im * im); }
	constexpr T Abs2() const noexcept { return re * re + im * im; }
	constexpr double Arg() const noexcept { return atan2(im, re); }
	constexpr bool IsZero() const noexcept { return re == 0 && im == 0; }

	constexpr T Real() const noexcept { return re; }
	constexpr T Imag() const noexcept { return im; }
	constexpr Complex Conj() const noexcept { return Complex(re, -im); }
	void SetReal(T re_) noexcept { re = re_; }
	void SetImag(T im_) noexcept { im = im_; }

	static constexpr Complex FromPolar(T r, T theta) noexcept { return Complex(r * std::cos(theta), r * std::sin(theta)); }
	static constexpr Complex Qpow(Complex a, long long b) noexcept {
		if (b == 0) return Complex(1, 0);
		if (b < 0) a = a.Conj(), b = -b;
		Complex res = Complex(1, 0);
		for (; b > 0; b >>= 1, a = a * a) if (b & 1) res = res * a;
		return res;
	}
};
}

#endif // RICH_COMPLEX
