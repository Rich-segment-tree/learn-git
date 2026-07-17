//高精度减法
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 10100, base = 10;
struct Int { //高精度
	int num[N];
	Int(int x = 0): num() {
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
	void write() {
		for (int i = num[0]; i >= 1; --i)
			cout << (char)(num[i] + '0');
		cout << '\n';
	}
	Int operator - (const Int &b) {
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
};
bool operator < (const Int &a, const Int &b) {
	if (a.num[0] != b.num[0])
		return a.num[0] < b.num[0];
	for (int i = a.num[0]; i >= 1; --i)
		if (a.num[i] != b.num[i])
			return a.num[i] < b.num[i];
	return 0;
}
bool operator == (const Int &a, const Int &b) {
	if (a.num[0] != b.num[0])
		return 0;
	for (int i = a.num[0]; i >= 1; --i)
		if (a.num[i] != b.num[i])
			return 0;
	return 1;
}
Int a, b;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	a.re();
	b.re();
	if (a < b) {
		cout << '-';
		swap(a, b);
	}
	if (a == b)
		return cout << 0, 0;
	Int c = a - b;
	c.write();
	return 0;
}
