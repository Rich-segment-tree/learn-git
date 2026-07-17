//²ð·Ö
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
//ifstream is("div.in",ios::in);
//ofstream os("div.out",ios::out);
//#define cin is
//#define cout os
const int MOD = 998244353, N = 1e6 + 10;
int t, n;
int yz[N], top;
int pos1[N], pos2[N];
int dp[6800][6800];
signed main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0), cout.tie(0);
	cin >> t;
	while (t--) {
		top = 0;
		cin >> n;
		int sqrtn = (int)sqrt(n);
		for (int i = 1; i * i <= n; ++i)
			if (n % i == 0) {
				yz[++top] = i;
				if (i * i != n) yz[++top] = n / i;
			}
		sort(yz + 1, yz + top + 1);
		for (int i = 1; i * 2 <= top + 1; ++i) {
			pos1[yz[i]] = i;
			pos2[yz[i]] = top - i + 1;
		}
		for (int i = 1; i <= top; ++i) {
			if (i == 1) dp[i][1] = 1;
			else dp[i][1] = 0;
			for (int j = 2; j <= top; ++j) {
				dp[i][j] = dp[i][j - 1];
				if (j > i) continue;
				if (yz[i] % yz[j] == 0) {
					int cnt = yz[i] / yz[j];
					int pos = (cnt <= sqrtn) ? pos1[cnt] : pos2[n / cnt];
					dp[i][j] += dp[pos][j - 1];
					dp[i][j] %= MOD;
				}
			}
		}
		cout << dp[top][top] - 1 << '\n';
	}
	return 0;
}
