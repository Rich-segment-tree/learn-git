//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
typedef const int cint;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
cint N = 1e5 + 10, base = 10;
struct Int {//¸ß¾«¶È
	int num[N];
	Int(cint x = 0): num() {
		for (int i = x; i; i /= base)
			num[++num[0]] = i % base;
		if (!num[0]) ++num[0];
	}
	void re() {
		num[0] = 0;
		char c = getchar();
		while (c < '0' || c > '9')
			c = getchar();
		while (c >= '0' && c <= '9')
			num[++num[0]] = (c - '0'), c = getchar();
		reverse(num + 1, num + num[0] + 1);
	}
	void write() const {
		for (int i = num[0]; i >= 1; --i)
			putchar(num[i] + '0');
		putchar('\n');
	}
	Int operator + (const Int &b) const {
		Int c;
		c.num[0] = max(num[0], b.num[0]);
		for (int i = 1; i <= c.num[0]; ++i) {
			c.num[i] += num[i] + b.num[i];
			c.num[i + 1] += c.num[i] / base;
			c.num[i] %= base;
		}
		if (c.num[c.num[0] + 1]) ++c.num[0];
		return c;
	}
	Int operator - (const Int &b) const {
		Int c;
		c.num[0] = max(num[0], b.num[0]);
		int jiewei = 0;
		for (int i = 1; i <= c.num[0]; ++i) {
			c.num[i] = num[i] - b.num[i] - jiewei;
			if (c.num[i] < 0)
				c.num[i] += base, jiewei = 1;
			else jiewei = 0;
		}
		while (c.num[0] > 1 && !c.num[c.num[0]])
			--c.num[0];
		return c;
	}
	Int operator * (const Int &b) const {
		Int c;
		c.num[0] = num[0] + b.num[0];
		for (int i = 1; i <= num[0]; ++i)
			for (int j = 1; j <= b.num[0]; ++j) {
				c.num[i + j - 1] += num[i] * b.num[j];
				c.num[i + j] += c.num[i + j - 1] / base;
				c.num[i + j - 1] %= base;
			}
		while (c.num[0] > 1 && !c.num[c.num[0]])
			--c.num[0];
		return c;
	}
	Int operator / (cint k) const {
		Int c;
		c.num[0] = num[0];
		int x = 0;
		for (int i = num[0]; i >= 1; --i) {
			x = x * base + num[i];
			c.num[i] = x / k;
			x %= k;
		}
		while (c.num[0] > 1 && !c.num[c.num[0]])
			--c.num[0];
		return c;
	}
};
bool operator < (const Int &a, const Int &b) {
	if (a.num[0] != b.num[0])
		return a.num[0] < b.num[0];
	for (int i = a.num[0]; i >= 1; --i)
		if (a.num[i] != b.num[i])
			return a.num[i] < b.num[i];
	return false;
}
bool operator > (const Int &a, const Int &b) {return b < a;}
bool operator <= (const Int &a, const Int &b) {return !(a > b);}
bool operator >= (const Int &a, const Int &b) {return !(a < b);}
Int d[210];
ll n;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	d[1] = 0;
	d[2] = 1;
	if (n == 1 || n == 2)
		return cout << n - 1, 0;
	for (int i = 3; i <= n; ++i)
		d[i] = (d[i - 1] + d[i - 2]) * (i - 1);
	d[n].write();
	return 0;
}
