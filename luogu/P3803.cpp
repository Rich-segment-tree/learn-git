// 【模板】多项式乘法（FFT）
#include <bits/stdc++.h>
using std::cin; using std::cout;
using db = double;
const db PI = acos(-1.0);
#define rep(i, a, b) for (auto i = (a), __end__ = (b); (i <= __end__); ++i)
template <typename Tp>
class Complex {
	Tp re, im;
  public:
	constexpr Complex(Tp re_ = 0, Tp im_ = 0): re(re_), im(im_) {}
	constexpr Complex &operator = (const Complex &oth) { re = oth.re; im = oth.im; return *this; }
	constexpr Complex operator - () const { return Complex(-re, -im); }

	constexpr Complex operator + (const Complex &oth) const { return Complex(re + oth.re, im + oth.im); }
	constexpr Complex operator - (const Complex &oth) const { return Complex(re - oth.re, im - oth.im); }
	constexpr Complex operator * (const Complex &oth) const { return Complex(re * oth.re - im * oth.im, re * oth.im + im * oth.re); }
	constexpr Complex &operator += (const Complex &oth) { re += oth.re; im += oth.im; return *this; }
	constexpr Complex &operator -= (const Complex &oth) { re -= oth.re; im -= oth.im; return *this; }
	constexpr Complex &operator *= (const Complex &oth) { Tp tmpre = re * oth.re - im * oth.im, tmpim = re * oth.im + im * oth.re; re = tmpre; im = tmpim; return *this; }

	constexpr Complex operator * (Tp k) const { return Complex(re * k, im * k); }
	constexpr friend Complex operator * (Tp k, const Complex &c) { return Complex(c.re * k, c.im * k); }
	constexpr Complex operator / (Tp k) const { return Complex(re / k, im / k); }
	constexpr Complex &operator *= (Tp k) { re *= k; im *= k; return *this; }
	constexpr Complex &operator /= (Tp k) { re /= k; im /= k; return *this; }

	constexpr bool operator == (const Complex &oth) const { return re == oth.re && im == oth.im; }
	constexpr bool operator != (const Complex &oth) const { return !(*this == oth); }

	constexpr Tp Real() const { return re; }
	constexpr Tp Imag() const { return im; }
	constexpr Complex conj() const { return Complex(re, -im); }
	constexpr void setReal(Tp re_) { re = re_; }
	constexpr void setImag(Tp im_) { im = im_; }
	constexpr Tp z() const { return std::sqrt(re * re + im * im); }
	constexpr Tp ang() const { return std::atan2(im, re); }

	constexpr static Complex FromPolar(Tp r, Tp theta) { return Complex(r * std::cos(theta), r * std::sin(theta)); }
};

using cpd = Complex<db>;
const int MAXN = (1 << 21) + 10;
cpd omg[MAXN], invomg[MAXN];
cpd omega(int n, int i) {
	return cpd::FromPolar(1.0, 2.0 * i * PI / n);
}
void Init(int n = MAXN - 5) {
	rep(i, 0, n - 1) {
		omg[i] = cpd::FromPolar(1.0, 2.0 * i * PI / n);
		invomg[i] = omg[i].conj();
	}
}
void FFTDiGui(cpd *a, int n, int inv) {
	if (n == 1) return;
	int m = (n >> 1);
	cpd a1[m], a2[m];
	rep(i, 0, m - 1) {
		a1[i] = a[i << 1];
		a2[i] = a[i << 1 | 1];
	}
	FFTDiGui(a1, m, inv), FFTDiGui(a2, m, inv);
	rep(i, 0, m - 1) {
		auto x = omega(n, i);
		a[i] = a1[i] + x * a2[i];
		a[i + m] = a1[i] - x * a2[i];
	}
}
void FFT(cpd *a, int n, bool inv) {
	int lim = 0;
	while ((1 << lim) < n) lim++;
	rep(i, 0, n - 1) {  // 蝴蝶置换
		int t = 0;
		rep(j, 0, lim - 1) {
			if ((i >> j) & 1)
				t |= (1 << (lim - j - 1)); // 二进制逆序
		}
		if (i < t) std::swap(a[i], a[t]);
		// i < t 的限制使得每对点只被交换一次（否则交换两次相当于没交换）
	}
	for (int len = 2; len <= n; len <<= 1) {
		int m = (len >> 1);
		for (int st = 0; st < n; st += len) {
			rep(i, 0, m - 1) {
				auto u = a[st + i];
				auto v = (inv ? invomg[n / len * i] : omg[n / len * i]) * a[st + m + i];
				// \omega_{len}^i = \omega_{len * n / len}^{i * n / len} = \omega_n^{i * n / len}
				a[st + i] += v;
				a[st + m + i] = u - v;
			}
		}
	}
	if (inv) rep(i, 0, n - 1) a[i] /= n;
}
int n, m;
cpd a[MAXN], b[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 0, n) {
		int x; cin >> x;
		a[i] = x;
	}
	rep(i, 0, m) {
		int x; cin >> x;
		b[i] = x;
	}
	int len = 1;
	while (len < n + m + 1) len <<= 1;
	Init(len);
	FFT(a, len, 0);
	FFT(b, len, 0);
	rep(i, 0, len - 1) a[i] *= b[i];
	FFT(a, len, 1);
	rep(i, 0, n + m) {
		cout << (long long)round(a[i].Real()) << ' ';
	}
	return 0;
}
