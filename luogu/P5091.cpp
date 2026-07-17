//【模板】扩展欧拉定理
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
#define int ll
//#define double ldb
#define gc getchar
int phi(int x) {
	int ans = 1, num = 1;
	for (int i = 2; i * i <= x; ++i) {
		if (x % i == 0) {
			num = i - 1, x = x / i;
			while (x % i == 0)
				num = num * i, x = x / i;
			ans = num * ans;
		}
	}
	if (x != 1) ans = ans * (x - 1);
	return ans;
}
int read(int mod) {
	int x = 0;
	bool g = false;
	char c = gc();
	while (c < '0' || '9' < c) c = gc();
	while ('0' <= c && c <= '9') {
		x = x * 10 + c - '0';
		if (x >= mod) x %= mod, g = true;
		c = gc();
	}
	if (g) return (x + mod);
	return x;
}
int a, m;
char b[20000100];
int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = (res * a) % m;
		a = (a * a) % m;
		b >>= 1;
	}
	return res;
}
signed main() {
	cin >> a >> m;
	cout << qpow(a, read(phi(m)));
	return 0;
}
