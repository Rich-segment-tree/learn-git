//Ð¡ Y Æ´Ä¾°ô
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
const int N = 1e5 + 10, MOD = 1e9 + 7, M = 5e3 + 10;
int n, a;
int num[N], maxn = INT_MIN, minn = INT_MAX;
int ans;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a;
		++num[a];
		maxn = max(maxn, a);
		minn = min(minn, a);
	}
	for (int i = minn + 1; i <= maxn; ++i) {
		if (num[i] >= 2) {
			for (int j = minn; j <= i / 2; ++j) {
				if (j != i - j)
					ans += num[i] * (num[i] - 1) * num[j] * num[i - j] / 2 % MOD;
				else if (num[j] >= 2 && j * 2 == i)
					ans += num[i] * (num[i] - 1) * num[i / 2] * (num[i / 2] - 1) / 4 % MOD;
				ans %= MOD;
			}
		}
	}
	cout << ans % MOD;
	return 0;
}
