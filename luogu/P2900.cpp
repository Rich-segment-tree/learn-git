//[USACO08MAR] Land Acquisition G
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
#define double long double
const int N = 50010;
int n, q[N];
double dp[N], k[N];
struct jvxing {
	int w, h;
	bool operator < (const jvxing &x) const {
		return h > x.h || (h == x.h && w > x.w);
	}
} a[N];
int slope(int i, int j) {
	return (dp[j - 1] - dp[i - 1]) / (a[i].h - a[j].h);
}
signed main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; ++i)
		cin >> a[i].w >> a[i].h;
	sort(a + 1, a + n + 1);
	int h = 1, t;
	for (int i = 1; i <= n; ++i) {
		if (a[h].w < a[i].w)
			a[++h] = a[i];
	}
	n = h;
	h = 1, t = 0;
	for (int i = 1; i <= n; ++i) {
		while (h < t && k[t - 1] >= slope(q[t], i))
			--t;
		k[t] = slope(q[t], i);
		q[++t] = i;
		while (h < t && k[h] <= a[i].w)
			++h;
		dp[i] = (double)a[q[h]].h * a[i].w + dp[q[h] - 1];
	}
	cout << (int)dp[n];
	return 0;
}
