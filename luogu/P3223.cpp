//[HNOI2012] 排队
#include <bits/stdc++.h>
using namespace std;
typedef const int cint;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
cint base = 10;
cint N = 1e5;
int n, m;
struct Int { //高精度
	int num[N];
	Int(const int x = 0): num() {
		for (int i = x; i; i /= base)
			num[++num[0]] = i % base;
		if (!num[0]) ++num[0];
	}
	void write() {
		for (int i = num[0]; i >= 1; --i)
			putchar(num[i] + '0');
		putchar('\n');
	}
	Int operator + (const Int &b) {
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
	Int operator * (const Int &b) {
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
};
Int A(int n, int m) {
	Int res = 1;
	if (m == 0) return res;
	if (m > n) return (Int)0;
	for (int i = n - m + 1; i <= n; ++i)
		res = res * i;
	return res;
}
Int ans = 1;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	ans = ans * A(n, n) * A(n + 1, 1) * A(2, 2) * A(n + 2, m - 1) * A(m, 1);
	ans = ans + (A(n, n) * A(n + 1, 2) * A(n + 3, m));
	ans.write();
	return 0;
}
