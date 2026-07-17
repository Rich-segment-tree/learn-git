//Mad MAD Sum
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
//ifstream is("mad.in", ios::in);
//ofstream os("mad.out", ios::out);
//#define cin is
//#define cout os
#define int ll
int t, n;
int a[200010];
int b[200010];
int cnt[200010];
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> n;
		int maxn, ans;
		maxn = ans = 0;
		for (int i = 1; i <= n; i++) {
			cnt[i] = 0;
			cin >> a[i];
			ans += a[i];
		}
		for (int i = 1; i <= n; i++) {
			cnt[a[i]]++;
			if (cnt[a[i]] == 2 && a[i] > maxn)
				maxn = a[i];
			b[i] = maxn;
		}
		for (int i = 1; i <= n; i++) {
			if (b[i] != b[i - 1] && b[i] != b[i + 1]) {
				ans += b[i];
				b[i] = b[i - 1];
				ans -= b[i];
			}
		}
		for (int i = 1; i <= n; i++)
			ans += b[n - i + 1] * i;
		cout << ans << endl;
	}
	return 0;
}
