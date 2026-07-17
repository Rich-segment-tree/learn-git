//语文成绩
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 5000010;
int n, p;
int a[N], cha[N];
int s, ans = INT_MAX;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> p;
	for (int i = 1; i <= n; ++i)
		cin >> a[i], cha[i] = a[i] - a[i - 1];
	while (p--) {
		int x, y, z;
		cin >> x >> y >> z;
		cha[x] += z;
		cha[y + 1] -= z;
	}
	for (int i = 1; i <= n; ++i) {
		s += cha[i];
		ans = min(ans, s);
	}
	cout << ans;
	return 0;
}
