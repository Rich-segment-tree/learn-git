//[HNOI2004] 高精度开根
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
const int N = 1401, base = 1000000000, num_of_digit = 9;
class Int {//高精度
  public:
	ll d[N];
	Int(int x = 0) {
		clear();
		d[0] = 0;
		do d[++d[0]] = x % base, x /= base; while (x);
	}
	Int(string s) {
		clear();
		d[0] = s.size();
		for (int i = 1; i <= d[0]; ++i)
			d[i] = s[d[0] - i] - '0';
	}
	void clear() {memset(d, 0, sizeof d);}
	Int operator + (const Int &b) const {
		Int c;
		c.d[0] = max(d[0], b.d[0]);
		for (int i = 1; i <= c.d[0]; ++i) {
			c.d[i] += d[i] + b.d[i];
			c.d[i + 1] += c.d[i] / base;
			c.d[i] %= base;
		}
		if (c.d[c.d[0] + 1] != 0) ++c.d[0];
		return c;
	}
	Int operator - (const Int &b) const {
		Int c;
		c.d[0] = max(d[0], b.d[0]);
		int jiewei = 0;
		for (int i = 1; i <= c.d[0]; ++i) {
			c.d[i] = d[i] - b.d[i] - jiewei;
			if (c.d[i] < 0) c.d[i] += base, jiewei = 1;
			else jiewei = 0;
		}
		while (c.d[0] > 1 && c.d[c.d[0]] == 0)
			--c.d[0];
		return c;
	}
	Int operator * (const Int &b) const {
		Int c = 0;
		c.d[0] = d[0] + b.d[0];
		for (int i = 1; i <= d[0]; ++i)
			for (int j = 1; j <= b.d[0]; ++j) {
				c.d[i + j - 1] += d[i] * b.d[j];
				c.d[i + j] += c.d[i + j - 1] / base;
				c.d[i + j - 1] %= base;
			}
		while (c.d[0] > 1 && c.d[c.d[0]] == 0)
			--c.d[0];
		return c;
	}
	Int operator / (const int &k) const {
		Int c;
		c.d[0] = d[0];
		int x = 0;
		for (int i = d[0]; i >= 1; --i) {
			x = x * base + d[i];
			c.d[i] = x / k;
			x %= k;
		}
		while (c.d[0] > 1 && c.d[c.d[0]] == 0)
			--c.d[0];
		return c;
	}
	Int operator % (const int &k) const {
		return *this - (*this / k * k);
	}
	Int operator ^ (const int &k) const {
		Int res = 1, a = *this;
		int b = k;
		while (b != 0) {
			if ((b & 1) == 1) res = res * a;
			a = a * a;
			b >>= 1;
		}
		return res;
	}
	friend istream &operator >> (istream &in, Int &a) {
		char c[N];
		in >> c;
		int lenc = strlen(c);
		a.d[0] = 1;
		for (int r = lenc - 1, l = 0; r >= 0; r = l - 1) {
			l = r - num_of_digit + 1;
			if (l < 0) l = 0;
			for (int i = l; i <= r; ++i)
				a.d[a.d[0]] = (a.d[a.d[0]] * 10) + (c[i] - '0');
			++a.d[0];
		}
		--a.d[0];
		return in;
	}
	friend ostream &operator << (ostream &out, Int &a) {
		while (a.d[0] > 1 && a.d[a.d[0]] == 0) --a.d[0];
		out << a.d[a.d[0]];
		for (int i = a.d[0] - 1; i >= 1; --i)
			out << setfill('0') << setw(num_of_digit) << a.d[i];
		out << ' ';
		return out;
	}
};
bool operator == (const Int &a, const Int &b) {
	if (a.d[0] != b.d[0]) return false;
	for (int i = a.d[0]; i >= 1; --i)
		if (a.d[i] != b.d[i]) return false;
	return true;
}
bool operator != (const Int &a, const Int &b) {return !(a == b);}
bool operator < (const Int &a, const Int &b) {
	if (a.d[0] != b.d[0]) return a.d[0] < b.d[0];
	for (int i = a.d[0]; i >= 1; --i)
		if (a.d[i] != b.d[i])
			return a.d[i] < b.d[i];
	return false;
}
bool operator > (const Int &a, const Int &b) {return b < a;}
bool operator <= (const Int &a, const Int &b) {return !(a > b);}
bool operator >= (const Int &a, const Int &b) {return !(a < b);}
int m;
Int n;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> m >> n;
	Int l = 0, r = n, ans;
	while (l <= r) {
		Int mid = (l + r) / 2;
		if (mid.d[0] * m - m + 1 <= n.d[0] && (mid ^ m) <= n)
			l = mid + 1, ans = mid;
		else r = mid - 1;
	}
	cout << ans;
	return 0;
}
