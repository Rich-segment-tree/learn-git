#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int base = 1e8;
const int wss = 8;
const int N = 331;
int ch;
int aux[N];
class Int {
  public:
	int p[N], sz;
  public:
	void cin() {
		this->clear();
		memset(aux, 0, sizeof(aux));
		int tot = 0, x = 0, y, k = 1;
		ch = getchar();
		int fu = 1;
		for (; ch < '0' || ch > '9'; ch = getchar()) {
			if (ch == '-')
				fu *= -1;
		}
		for (; ch >= '0' && ch <= '9'; ch = getchar()) {
			if (tot == 1 && aux[tot] == 0)
				aux[tot] = ch - '0';
			else
				aux[++tot] = ch - '0';
		}
		sz = (tot + wss - 1) / wss;
		y = (tot - 1) % wss + 1;
		for (int i = tot; i >= y; i -= wss, x = 0) {
			for (int j = wss - 1; j >= 0; --j) {
				if (i <= j)
					continue;
				x = x * 10 + aux[i - j];
			}
			p[k++] = x;
		}
		p[sz] *= fu;
	}
	void cout(bool u = false) {
		if (sz == 0) {
			printf("inf");
			return;
		}
		printf("%d", p[sz]);
		for (int i = sz - 1; i; --i)
			printf("%08d", p[i]);
		if (u)
			printf("\n");
	}
  public:
	inline Int operator =(const int &d) {
		int b = d;
		int fu = 1;
		if (b < 0) {
			b *= -1;
			fu = -1;
		}
		this->clear();
		do {
			p[++sz] = b % base;
			b /= base;
		} while (b);
		p[sz] *= fu;
		return *this;
	}
	inline Int operator =(const ll &d) {
		ll b = d;
		int fu = 1;
		if (b < 0) {
			b *= -1;
			fu = -1;
		}
		this->clear();
		do {
			p[++sz] = int(b % base);
			b /= base;
		} while (b);
		p[sz] *= fu;
		return *this;
	}
	inline Int operator +(const int &d) {
		ll x = d;
		int fu = 1;
		Int c;
		if (p[sz] < 0 && x < 0) {
			p[sz] *= -1;
			x *= -1;
			fu = -1;
		}
		else if (p[sz] < 0) {
			p[sz] *= -1;
			return (c = x) - *this;
		}
		else if (x < 0) {
			x *= -1;
			return *this - x;
		}
		for (int i = 1; i <= sz && x; ++i) {
			x = x + p[i];
			p[i] = int(x % base);
			x = x / base;
		}
		if (x)
			p[++sz] = (int)x;
		p[sz] *= fu;
		return *this;
	}
	inline Int operator +(const ll &d) {
		ll x = d;
		int fu = 1;
		Int c;
		if (p[sz] < 0 && x < 0) {
			p[sz] *= -1;
			x *= -1;
			fu = -1;
		}
		else if (p[sz] < 0) {
			p[sz] *= -1;
			return (c = x) - *this;
		}
		else if (x < 0) {
			x *= -1;
			return *this - x;
		}
		for (int i = 1; i <= sz && x; ++i) {
			x = x + p[i];
			p[i] = int(x % base);
			x = x / base;
		}
		if (x)
			p[++sz] = (int)x;
		p[sz] *= fu;
		return *this;
	}
	inline Int operator +(const Int &d) {
		Int c, a = *this, b = d;
		int fu = 1;
		if (a.p[a.sz] < 0 && b.p[b.sz] < 0) {
			a.p[a.sz] *= -1;
			b.p[b.sz] *= -1;
			fu = -1;
		}
		else if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			return b - a;
		}
		else if (b.p[b.sz] < 0) {
			b.p[b.sz] *= -1;
			return a - b;
		}
		if (a < b)
			a.swap(b);
		if (b.sz < 3) {
			c = a + b.toLL();
			c.p[c.sz] *= fu;
			return c;
		}
		ll x = 0;
		for (int i = 1; i <= a.sz; ++i) {
			x = x + a.p[i] + b.p[i];
			c.p[i] = int(x % base);
			x = x / base;
		}
		c.sz = a.sz;
		if (x)
			c.p[++c.sz] = (int)x;
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator -(const Int &d) {
		Int a = *this, c, b = d;
		int fu = 1;
		if (a.p[a.sz] < 0 && b.p[b.sz] < 0) {
			a.p[a.sz] *= -1;
			b.p[b.sz] *= -1;
			fu *= -1;
		}
		else if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			c = a + b;
			c.p[c.sz] *= -1;
			return c;
		}
		else if (b.p[b.sz] < 0) {
			b.p[b.sz] *= -1;
			return a + b;
		}
		ll x = 1;
		if (a < b) {
			a.swap(b);
			fu *= -1;
		}
		if (a == b)
			return c = 0;
		for (int i = 1; i <= a.sz; ++i) {
			x = x + a.p[i] + base - 1 - b.p[i];
			c.p[i] = int(x % base);
			x = x / base;
		}
		for (c.sz = a.sz; c.p[c.sz] == 0; --c.sz);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator -(const int &d) {
		Int c;
		int b = d;
		int fu = 1;
		if (p[sz] < 0 && b < 0) {
			p[sz] *= -1;
			b *= -1;
			fu *= -1;
		}
		else if (p[sz] < 0) {
			p[sz] *= -1;
			c = *this + b;
			c.p[c.sz] *= -1;
			return c;
		}
		else if (b < 0) {
			b *= -1;
			return *this + b;
		}
		c = *this - (c = b);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator -(const ll &d) {
		Int c;
		ll b = d;
		int fu = 1;
		if (p[sz] < 0 && b < 0) {
			p[sz] *= -1;
			b *= -1;
			fu *= -1;
		}
		else if (p[sz] < 0) {
			p[sz] *= -1;
			c = *this + b;
			c.p[c.sz] *= -1;
			return c;
		}
		else if (b < 0) {
			b *= -1;
			return *this + b;
		}
		c = *this - (c = b);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator *(const int &d) {
		Int a = *this, c;
		int b = d;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b < 0) {
			b *= -1;
			fu *= -1;
		}
		ll x = 0;
		if ((b == 0 || a.sz == 1) && a.p[a.sz] == 0)
			return c = 0;
		for (int i = 1; i <= a.sz; ++i) {
			x = x + 1ll * a.p[i] * b;
			c.p[i] = int(x % base);
			x = x / base;
		}
		c.sz = a.sz;
		for (; x; x /= base)
			c.p[++c.sz] = int(x % base);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator *(const Int &d) {
		Int a = *this, b = d, c;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b.p[b.sz] < 0) {
			b.p[b.sz] *= -1;
			fu *= -1;
		}
		if (a < b)
			a.swap(b);
		if (b.sz < 2)
			return a * b.toLL(fu);
		if (b.sz == 1 && b.p[b.sz] == 0)
			return c = 0;
		ll x = 0;
		for (int i = 1; i < a.sz + b.sz || x; ++i) {
			int l = 1, r = b.sz, k = i;
			if (i <= b.sz)
				r = i;
			if (i > a.sz) {
				l = i - a.sz + 1;
				k = a.sz;
			}
			for (int j = l; j <= r; ++j, --k)
				x += 1ll * a.p[k] * b.p[j];
			c.p[++c.sz] = int(x % base);
			x = x / base;
		}
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator *(const ll &d) {
		Int a = *this, c;
		ll b = d;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b < 0) {
			b *= -1;
			fu *= -1;
		}
		if (d > 2e9)
			return a * (c = d);
		ll x = 0;
		if ((b == 0 || a.sz == 1) && a.p[a.sz] == 0)
			return c = 0;
		for (int i = 1; i <= a.sz; ++i) {
			x = x + 1ll * a.p[i] * b;
			c.p[i] = int(x % base);
			x = x / base;
		}
		c.sz = a.sz;
		for (; x; x /= base)
			c.p[++c.sz] = int(x % base);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator /(const int &d) {
		Int a = *this, c;
		int b = d;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b < 0) {
			b *= -1;
			fu *= -1;
		}
		ll x = 0;
		if (b == 0)
			return c;
		for (int i = a.sz; i; --i) {
			x = x * base + a.p[i];
			c.p[i] = int(x / b);
			x = x % b;
		}
		for (c.sz = a.sz; c.p[c.sz] == 0 && c.sz > 1; --c.sz);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator /(const ll &d) {
		Int a = *this, c;
		ll b = d;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b < 0) {
			b *= -1;
			fu *= -1;
		}
		ll x = 0;
		if (b == 0)
			return c;
		for (int i = a.sz; i; --i) {
			x = x * base + a.p[i];
			c.p[i] = int(x / b);
			x = x % b;
		}
		for (c.sz = a.sz; c.p[c.sz] == 0 && c.sz > 1; --c.sz);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator /(const Int &d) {
		Int a = *this, b = d, c, ce;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b.p[b.sz] < 0) {
			b.p[b.sz] *= -1;
			fu *= -1;
		}
		if (b.sz == 1 && b.p[b.sz] == 0)
			return c;
		if (a < b)
			return c = 0;
		if (a == b)
			return c = 1;
		if (b.sz < 2)
			return a / b.toLL(fu);
		for (int i = a.sz; i; --i) {
			for (int j = ++ce.sz; j > 1; --j)
				ce.p[j] = ce.p[j - 1];
			ce.p[1] = a.p[i];
			if (ce < b)
				continue;
			int l = 0, r = base, x;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (b * mid <= ce) {
					x = mid;
					l = mid + 1;
				}
				else
					r = mid - 1;
			}
			c.p[i] = x;
			ce = ce - b * x;
		}
		for (c.sz = a.sz; c.p[c.sz] == 0 && c.sz > 1; --c.sz);
		c.p[c.sz] *= fu;
		return c;
	}
	inline Int operator %(const int &d) {
		Int a = *this, c;
		int b = d;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b < 0) {
			b *= -1;
			fu *= -1;
		}
		ll x = 0;
		if (d == 0)
			return c;
		for (int i = a.sz; i; --i)
			x = (x * base + a.p[i]) % b;
		return c = x * fu;
	}
	inline Int operator %(const ll &d) {
		Int a = *this, c;
		ll b = d;
		int fu = 1;
		if (a.p[a.sz] < 0)
			a.p[a.sz] *= -1, fu *= -1;
		if (b < 0) {
			b *= -1;
			fu *= -1;
		}
		ll x = 0;
		if (d == 0)
			return c;
		for (int i = a.sz; i; --i)
			x = (x * base + a.p[i]) % b;
		return c = x * fu;
	}
	inline Int operator % (const Int &d) {
		Int a = *this, b = d, ce;
		int fu = 1;
		if (a.p[a.sz] < 0) {
			a.p[a.sz] *= -1;
			fu *= -1;
		}
		if (b.p[b.sz] < 0) {
			b.p[b.sz] *= -1;
			fu *= -1;
		}
		if (b.sz == 1 && b.p[b.sz] == 0)
			return ce;
		if (a < b)
			return a;
		if (a == b)
			return ce = 0;
		if (b.sz < 2)
			return a % b.toLL(fu);
		for (int i = a.sz; i; --i) {
			if (!(ce.sz == 1 && ce.p[ce.sz] == 0)) {
				for (int j = ++ce.sz; j > 1; --j)
					ce.p[j] = ce.p[j - 1];
			}
			ce.p[1] = a.p[i];
			if (ce < b)
				continue;
			int l = 0, r = base, x;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (ce < b * mid)
					r = mid - 1;
				else {
					x = mid;
					l = mid + 1;
				}
			}
			ce = ce - b * x;
		}
		ce.p[ce.sz] *= fu;
		return ce;
	}
	inline Int operator ^(const ll &y) {
		ll b = y;
		Int ret, x;
		ret.p[1] = 1;
		ret.sz = 1;
		x.p[1] = 2;
		x.sz = 1;
		while (b) {
			if (b & 1)
				ret = ret * x;
			x = x * x;
			b /= 2;
		}
		return ret;
	}
  public:
	inline Int operator +=(int &b) {
		return *this = *this + b;
	}
	inline Int operator -=(int &b) {
		return *this = *this - b;
	}
	inline Int operator *=(int &b) {
		return *this = *this * b;
	}
	inline Int operator /=(int &b) {
		return *this = *this / b;
	}
	inline Int operator %=(int &b) {
		return *this = *this % b;
	}
	inline Int operator +=(ll &b) {
		return *this = *this + b;
	}
	inline Int operator -=(ll &b) {
		return *this = *this - b;
	}
	inline Int operator *=(ll &b) {
		return *this = *this * b;
	}
	inline Int operator /=(ll &b) {
		return *this = *this / b;
	}
	inline Int operator %=(ll &b) {
		return *this = *this % b;
	}
	inline Int operator +=(Int &b) {
		return *this = *this + b;
	}
	inline Int operator -=(Int &b) {
		return *this = *this - b;
	}
	inline Int operator *=(Int &b) {
		return *this = *this * b;
	}
	inline Int operator /=(Int &b) {
		return *this = *this / b;
	}
	inline Int operator %=(Int &b) {
		return *this = *this % b;
	}
	inline Int operator ^(ll &b) {
		return *this = *this ^ b;
	}
	inline bool operator <(const int &b)const {
		Int c;
		return *this < (c = b);
	}
	inline bool operator <=(const int &b)const {
		Int c;
		return *this <= (c = b);
	}
	inline bool operator >(const int &b)const {
		Int c;
		return *this > (c = b);
	}
	inline bool operator >=(const int &b)const {
		Int c;
		return *this >= (c = b);
	}
	inline bool operator ==(const int &b)const {
		Int c;
		return *this == (c = b);
	}
	inline bool operator !=(const int &b)const {
		Int c;
		return *this != (c = b);
	}
	inline bool operator <(const ll &b)const {
		Int c;
		return *this < (c = b);
	}
	inline bool operator <=(const ll &b)const {
		Int c;
		return *this <= (c = b);
	}
	inline bool operator >(const ll &b)const {
		Int c;
		return *this > (c = b);
	}
	inline bool operator >=(const ll &b)const {
		Int c;
		return *this >= (c = b);
	}
	inline bool operator ==(const ll &b)const {
		Int c;
		return *this == (c = b);
	}
	inline bool operator !=(const ll &b)const {
		Int c;
		return *this != (c = b);
	}
	inline bool operator ==(const Int &b)const {
		if (sz ^ b.sz)
			return false;
		for (int i = sz; i; i--) {
			if (p[i]^b.p[i])
				return false;
		}
		return true;
	}
	inline bool operator !=(const Int &b)const {
		if (sz ^ b.sz)
			return true;
		for (int i = sz; i; i--) {
			if (p[i]^b.p[i])
				return true;
		}
		return false;
	}
	inline bool operator <(const Int &b)const {
		if (sz ^ b.sz)
			return sz < b.sz;
		for (int i = sz; i; i--) {
			if (p[i]^b.p[i])
				return p[i] < b.p[i];
		}
		return false;
	}
	inline bool operator <=(const Int &b)const {
		if (sz ^ b.sz)
			return sz < b.sz;
		for (int i = sz; i; i--) {
			if (p[i]^b.p[i])
				return p[i] < b.p[i];
		}
		return true;
	}
	inline bool operator >(const Int &b)const {
		if (sz ^ b.sz)
			return sz > b.sz;
		for (int i = sz; i; i--) {
			if (p[i]^b.p[i])
				return p[i] > b.p[i];
		}
		return false;
	}
	inline bool operator >=(const Int &b)const {
		if (sz ^ b.sz)
			return sz > b.sz;
		for (int i = sz; i; i--) {
			if (p[i]^b.p[i])
				return p[i] > b.p[i];
		}
		return true;
	}
  public:
	inline Int() {
		clear();
	}
	inline Int(int x) {
		*this = x;
	}
	inline Int(ll x) {
		*this = x;
	}
	inline void clear() {
		sz = 0;
		memset(p, 0, sizeof(p));
	}
	inline void swap(Int &b) {
		Int c = *this;
		*this = b;
		b = c;
	}
	inline ll toLL(int fu = 1) {
		ll x = 0;
		if (p[sz] < 0) {
			p[sz] *= -1;
			fu = -1;
		}
		for (int i = sz; i; --i)
			x = x * base + p[i];
		return x * fu;
	}
};
int main() {
	return 0;
}
