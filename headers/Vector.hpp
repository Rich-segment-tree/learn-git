#ifndef RICH_VECTOR
#define RICH_VECTOR

#include <cmath>
#include <type_traits>
#include <algorithm>
#include <utility>

namespace Rich {
namespace Vector {
template <class T> struct Point2 { T x, y; };
template <class T> struct Point3 { T x, y, z; };
template <class T>
class Vec2 {
	T x_, y_;
  public:
	constexpr Vec2() noexcept : x_(0), y_(0) {}
	constexpr Vec2(T x, T y) noexcept : x_(x), y_(y) {}
	constexpr Vec2 &operator = (const Vec2 &oth) noexcept { x_ = oth.x_; y_ = oth.y_; return *this; }
	constexpr Vec2 operator - () const noexcept { return Vec2(-x_, -y_); }

	constexpr Vec2 operator + (const Vec2 &oth) const noexcept { return Vec2(x_ + oth.x_, y_ + oth.y_); }
	constexpr Vec2 operator - (const Vec2 &oth) const noexcept { return Vec2(x_ - oth.x_, y_ - oth.y_); }
	constexpr Vec2 operator * (T k) const noexcept { return Vec2(x_ * k, y_ * k); }
	friend constexpr Vec2 operator * (T k, const Vec2 &v) noexcept { return Vec2(v.x_ * k, v.y_ * k); }
	constexpr Vec2 operator / (T k) const noexcept { return Vec2(x_ / k, y_ / k); }
	constexpr Vec2 &operator += (const Vec2 &oth) noexcept { return *this = *this + oth; }
	constexpr Vec2 &operator -= (const Vec2 &oth) noexcept { return *this = *this - oth; }
	constexpr Vec2 &operator *= (T k) noexcept { return *this = *this * k; }
	constexpr Vec2 &operator /= (T k) noexcept { return *this = *this / k; }

	constexpr bool operator == (const Vec2 &oth) const noexcept { return x_ == oth.x_ && y_ == oth.y_; }
	constexpr bool operator != (const Vec2 &oth) const noexcept { return !(*this == oth); }

	constexpr double Abs() const noexcept { return std::sqrt(x_ * x_ + y_ * y_); }
	constexpr T Abs2() const noexcept { return x_ * x_ + y_ * y_; }
	constexpr double Arg() const noexcept { return atan2(y_, x_); }

	constexpr T x() const noexcept { return x_; }
	constexpr T y() const noexcept { return y_; }
	constexpr void Setx(T x) noexcept { x_ = x; }
	constexpr void Sety(T y) noexcept { y_ = y; }

	static constexpr T Dot(const Vec2 &v1, const Vec2 &v2) noexcept { return v1.x_ * v2.x_ + v1.y_ * v2.y_; }
	static constexpr T Cross(const Vec2 &v1, const Vec2 &v2) noexcept { return v1.x_ * v2.y_ - v1.y_ * v2.x_; }
	static constexpr Vec2 FromPolar(T r, double theta) noexcept { return Vec2(r * std::cos(theta), r * std::sin(theta)); }
};
} using namespace Vector;
} // namespace Rich

#endif // RICH_VECTOR
