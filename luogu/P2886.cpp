//  [USACO07NOV] Cow Relays G
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e6 + 10, MAXT = 110;
int n, t, s, e;
int num[1010], tol;
struct Mat {
	ll a[MAXT << 1][MAXT << 1];
	Mat operator * (const Mat &B) {
		Mat res;
		memset(res.a, 0x3f, sizeof res.a);
		for (int k = 1; k <= tol; ++k) {
			for (int i = 1; i <= tol; ++i) {
				for (int j = 1; j <= tol; ++j) {
					res.a[i][j] = std::min(res.a[i][j], a[i][k] + B.a[k][j]);
				}
			}
		}
		return res;
	}
};
Mat Qpow(Mat A, ll b) {
	Mat res = A; --b;
	for (; b; A = A * A, b >>= 1)
		if (b & 1) res = res * A;
	return res;
}
void AddPoint(int u) {
	if (!num[u]) num[u] = ++tol;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> t >> s >> e;
	AddPoint(s); AddPoint(e);
	Mat A;
	memset(A.a, 0x3f, sizeof A.a);
	for (int i = 1; i <= t; ++i) {
		int w, u, v; cin >> w >> u >> v;
		AddPoint(u), AddPoint(v);
		A.a[num[u]][num[v]] = std::min(A.a[num[u]][num[v]], (ll)w);
		A.a[num[v]][num[u]] = std::min(A.a[num[v]][num[u]], (ll)w);
	}
	A = Qpow(A, n);
	cout << A.a[num[s]][num[e]];
	return 0;
}