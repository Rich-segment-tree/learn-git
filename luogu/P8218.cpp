//【深进1.例1】求区间和
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 100010;
int n, m;
int a[N], s[N];
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; ++i)
		cin >> a[i], s[i] = s[i - 1] + a[i];
	cin >> m;
	while (m--) {
		int l, r;
		cin >> l >> r;
		cout << s[r] - s[l - 1] << '\n';
	}
	return 0;
}
