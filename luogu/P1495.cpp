//【模板】中国剩余定理（CRT）/ 曹冲养猪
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
int gcd(int a, int b) {
	return b ? gcd(b, a % b) : a;
}
int lcm(int a, int b) {
	return a / gcd(a, b) * b;
}
int a[15], b[15], n, ans, tmp;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; ++i)
		cin >> a[i] >> b[i];
	tmp = a[1], ans = b[1];
	for (int i = 2; i <= n; ++i) {
		while (ans % a[i] != b[i])
			ans += tmp;
		tmp = lcm(tmp, a[i]);
	}
	cout << ans;
	return 0;
}

