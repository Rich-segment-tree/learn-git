//64位整数乘法
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
ll a, b, p;
ll qmul(ll a, ll b) {
	ll res = 0;
	a %= p;
	while (b) {
		if (b & 1) res = (res + a) % p;
		a = (a + a) % p;
		b >>= 1;
	}
	return res;
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> a >> b >> p;
	cout << qmul(a, b);
	return 0;
}
