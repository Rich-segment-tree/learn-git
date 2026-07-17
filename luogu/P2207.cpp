//Photo
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
int n, k;
struct enemy {
	int l, r;
} e[1010];
bool operator < (const enemy &a, const enemy &b) {
	return a.l == b.l ? a.r < b.r : a.l < b.l;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> k;
	for (int i = 1, a, b; i <= k; i++) {
		cin >> a >> b;
		e[i].l = min(a, b);
		e[i].r = max(a, b);
	}
	sort(e + 1, e + k + 1);
	int ans = 1, tmp = -1;
	for (int i = 1; i <= k; i++) {
		if (e[i].l >= tmp) {
			ans++;
			tmp = e[i].r;
		}
		else if (e[i].r < tmp)
			tmp = e[i].r;
	}
	cout << ans;
	return 0;
}
