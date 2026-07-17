// upd: 2025/07/16

#ifndef Rich_INT
#define Rich_INT

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>

namespace Rich {
template<const int N>
class Int {
  private:
	static constexpr int base = 10, digitnum = 1;
	using ll = long long;
	using db = double;
	using str = std::string;
  public:
	ll d[N];
	int len;
	void Clear() { memset(d, 0, sizeof d); len = 0; }
	Int(int x = 0) {
		Clear();
		do {
			d[++len] = x % base;
			x /= base;
		} while (x);
	}
	Int(ll x) {
		Clear();
		do {
			d[++len] = x % base;
			x /= base;
		} while (x);
	}
	Int(str &s) {
		Clear();
		len = 1;
		for (int r = s.size() - 1, l = 0; r >= 0; r = l - 1) {
			l = r - digitnum + 1;
			if (l < 0) l = 0;
			for (int i = l; i <= r; ++i) d[len] = (d[len] * 10) + (s[i] - '0');
			++len;
		}
		--len;
	}
	Int operator + (const int &b) const {
		Int c = *this;
		c.d[1] += b;
		for (int i = 1; i <= c.len; ++i) {
			if (c.d[i] >= base) {
				c.d[i + 1] += c.d[i] / base;
				c.d[i] %= base;
			}
			else break;
		}
		if (c.d[c.len + 1] != 0) ++c.len;
		return c;
	}
	Int operator + (const ll &b) const {
		Int c = *this;
		c.d[1] += b;
		for (int i = 1; i <= c.len; ++i) {
			if (c.d[i] >= base) {
				c.d[i + 1] += c.d[i] / base;
				c.d[i] %= base;
			}
			else break;
		}
		if (c.d[c.len + 1] != 0) ++c.len;
		return c;
	}
	Int operator + (const Int &b) const {
		Int c;
		c.len = std::max(len, b.len);
		for (int i = 1; i <= c.len; ++i) {
			c.d[i] += d[i] + b.d[i];
			c.d[i + 1] += c.d[i] / base;
			c.d[i] %= base;
		}
		if (c.d[c.len + 1] != 0) ++c.len;
		return c;
	}
	Int operator += (const int &b) { return *this = *this + b; }
	Int operator += (const ll &b) { return *this = *this + b; }
	Int operator += (const Int &b) { return *this = *this + b; }
	Int operator - (const int &b) const {
		Int c = *this;
		c.d[1] -= b;
		for (int i = 1; i <= c.len; ++i) {
			if (c.d[i] < 0) {
				ll x = -c.d[i];
				if (x % base == 0) {
					c.d[i + 1] -= x / base;
					c.d[i] = 0;
				}
				else {
					c.d[i + 1] -= x / base + 1;
					c.d[i] += base * (x / base + 1);
				}
			}
			else break;
		}
		while (c.len > 1 && c.d[c.len] == 0) --c.len;
		return c;
	}
	Int operator - (const ll &b) const {
		Int c = *this;
		c.d[1] -= b;
		for (int i = 1; i <= c.len; ++i) {
			if (c.d[i] < 0) {
				ll x = -c.d[i];
				if (x % base == 0) {
					c.d[i + 1] -= x / base;
					c.d[i] = 0;
				}
				else {
					c.d[i + 1] -= (x / base + 1);
					c.d[i] += base * (x / base + 1);
				}
			}
			else break;
		}
		while (c.len > 1 && c.d[c.len] == 0) --c.len;
		return c;
	}
	Int operator - (const Int &b) const {
		Int c;
		c.len = std::max(len, b.len);
		int num = 0;
		for (int i = 1; i <= c.len; ++i) {
			c.d[i] = d[i] - b.d[i] - num;
			if (c.d[i] < 0) c.d[i] += base, num = 1;
			else num = 0;
		}
		while (c.len > 1 && c.d[c.len] == 0) --c.len;
		return c;
	}
	Int operator -= (const int &b) { return *this = *this - b; }
	Int operator -= (const ll &b) { return *this = *this - b; }
	Int operator -= (const Int &b) { return *this = *this - b; }
	Int operator * (const int &b) {
		Int c = *this;
		for (int i = 1; i <= c.len; ++i) c.d[i] *= b;
		for (int i = 1; i <= c.len; ++i) {
			c.d[i + 1] += c.d[i] / base;
			c.d[i] %= base;
		}
		c.len += b / base + 1;
		while (c.len > 1 && c.d[c.len] == 0) --c.len;
		return c;
	}
	Int operator * (const ll &b) {
		Int c = *this;
		for (int i = 1; i <= c.len; ++i) c.d[i] *= b;
		for (int i = 1; i <= c.len; ++i) {
			c.d[i + 1] += c.d[i] / base;
			c.d[i] %= base;
		}
		c.len += b / base + 1;
		while (c.len > 1 && c.d[c.len] == 0) --c.len;
		return c;
	}
	Int operator * (const Int &bb) {
		int lena = len, lenb = bb.len;
		int n = 1;
		std::complex<db> a[N], b[N], omg[N], inv[N];
		while (n < lena + lenb) n = (n << 1);
		for (int i = 0; i < lena; ++i) a[i].real(d[i + 1]);
		for (int i = 0; i < lenb; ++i) b[i].real(bb.d[i + 1]);
		auto PI = acos(-1.0);
		for (int i = 0; i < n; ++i) {
			omg[i] = std::complex<db>(cos(2.0 * i * PI / n), sin(2.0 * i * PI / n));
			inv[i] = conj(omg[i]);
		}
		FFT(a, omg, n); FFT(b, omg, n);
		for (int i = 0; i < n; ++i) a[i] *= b[i];
		FFT(a, inv, n);
		Int res;
		for (int i = 1; i <= n; ++i) {
			res.d[i] += floor(a[i - 1].real() / n + 0.5);
			res.d[i + 1] += res.d[i] / base;
			res.d[i] %= base;
		}
		res.len = res.d[lena + lenb] ? lena + lenb : lena + lenb - 1;
		return res;
	}
	Int operator *= (const int &b) { return *this = *this * b; }
	Int operator *= (const ll &b) { return *this = *this * b; }
	Int operator *= (const Int &b) { return *this = *this * b; }
	Int operator / (const int k) const {
		Int c;
		c.len = len;
		int x = 0;
		for (int i = len; i >= 1; --i) {
			x = x * base + d[i];
			c.d[i] = x / k;
			x %= k;
		}
		while (c.len > 1 && c.d[c.len] == 0) --c.len;
		return c;
	}
	Int operator / (const ll k) const {
		Int c;
		c.len = len;
		ll x = 0;
		for (int i = len; i >= 1; --i) {
			x = x * base + d[i];
			c.d[i] = x / k;
			x %= k;
		}
		while (c.len > 1 && c.d[c.len] == 0) --c.len;
		return c;
	}
	Int operator /= (const int k) { return *this = *this / k; }
	Int operator /= (const ll k) { return *this = *this / k; }
	int operator % (const int p) const {
		int x = 0;
		for (int i = len; i >= 1; --i) x = (x * base + d[i]) % p;
		return x;
	}
	ll operator % (const ll p) const {
		ll x = 0;
		for (int i = len; i >= 1; --i) x = (x * base + d[i]) % p;
		return x;
	}
	Int operator ^ (int b) const {
		Int res = 1, a = *this;
		for (; b; a = a * a, b >>= 1)
			if (b & 1) res = res * a;
		return res;
	}
	Int operator ^ (ll b) const {
		Int res = 1, a = *this;
		for (; b; a = a * a, b >>= 1)
			if (b & 1) res = res * a;
		return res;
	}
	friend std::istream &operator >> (std::istream &is, Int &a) {
		str s;
		is >> s;
		a = s;
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, Int &a) {
		os << a.d[a.len];
		for (int i = a.len - 1; i >= 1; --i) {
			os << std::setfill('0') << std::setw(a.digitnum) << a.d[i];
			return os;
		}
private:
		void FFT(std::complex<db> *a, std::complex<db> *omg, const int n) {
			int lim = 0;
			while ((1 << lim) < n) ++lim;
			for (int i = 0; i < n; ++i) {
				int t = 0;
				rep(j, 0, lim - 1)
				if ((i >> j) & 1)
					t |= (1 << (lim - j - 1));
				if (i < t) std::swap(a[i], a[t]);
			}
			for (int l = 2; l <= n; l *= 2) {
				int m = l / 2;
				for (std::complex<db> *p = a; p != a + n; p += l)
					rep(i, 0, m - 1) {
					std::complex<db> t = omg[n / l * i] * p[i + m];
					p[i + m] = p[i] - t;
					p[i] += t;
				}
			}
		}
	};
	template<const int N>
	bool operator == (const Int<N> &a, const Int<N> &b) {
		if (a.len != b.len) return false;
		pre(i, a.len, 1)
		if (a.d[i] != b.d[i]) return false;
		return true;
	}
	template<const int N>
	bool operator != (const Int<N> &a, const Int<N> &b) { return !(a == b); }
	template<const int N>
	bool operator < (const Int<N> &a, const Int<N> &b) {
		if (a.len != b.len) return a.len < b.len;
		pre(i, a.len, 1)
		if (a.d[i] != b.d[i]) return a.d[i] < b.d[i];
		return false;
	}
	template<const int N>
	bool operator > (const Int<N> &a, const Int<N> &b) { return b < a; }
	template<const int N>
	bool operator <= (const Int<N> &a, const Int<N> &b) { return !(b < a); }
	template<const int N>
	bool operator >= (const Int<N> &a, const Int<N> &b) { return !(a < b); }
	template<const int N>
	Int<N> IntSqrt(Int<N> &a, int b) { // a 的 b 次方根(取整)
		Int<N> l = 0, r = a, ans;
		while (l <= r) {
			Int<N> mid = (l + r) / 2;
			if (mid.len * b - b + 1 <= a.len && (mid ^ b) <= a) // mid 最少的位数 <= a 的位数
				l = mid + 1, ans = mid;
			else r = mid - 1;
		}
		return ans;
	}
	template<const int N>
	Int<N> IntGcd(Int<N> a, Int<N> b) { //高精 gcd
		if (a < b) swap(a, b);
		int r = 0; // 2 的次数
		while (b > Int<N>(0)) {
			if (a.d[1] % 2 == 0 && b.d[1] % 2 == 0)
				a = a / 2, b = b / 2, ++r;
			else if (a.d[1] % 2 == 0 && b.d[1] % 2 != 0)
				a = a / 2;
			else if (a.d[1] % 2 != 0 && b.d[1] % 2 == 0)
				b = b / 2;
			else a = (a - b) / 2;
			if (a < b) swap(a, b);
		}
		rep(i, 1, r) a = a * 2;
		return a;
	}
}

#endif // Rich_INT
