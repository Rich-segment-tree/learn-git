//Magic Will Save the World
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
bitset<1000010> dp;
int t, w, f, n, sum;
int a[110];
signed main() {
	cin >> t;
	while (t--) {
		cin >> w >> f >> n;
		int sum = 0, minn = 1e9;
		dp.reset();
		dp.set(0, 1);
		for (int i = 0; i < n; i++) {
			cin >> a[i];
			sum += a[i];
			dp |= dp << a[i];
		}
		for (int i = 0; i <= sum; i++)
			if (dp[i])
				minn = min(minn, max((i + w - 1) / w, (sum - i + f - 1) / f));
		cout << minn << '\n';
	}
	return 0;
}
