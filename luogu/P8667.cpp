#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MAXN = 2e5 + 10;
const int MAXV = 1e5 + 5;

int cntA[MAXV], cntC[MAXV];
int preA[MAXV], sufC[MAXV];
int n, b[MAXN];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int x; cin >> x;
		cntA[x]++;
	}
	preA[0] = cntA[0];
	for (int i = 1; i < MAXV; i++)
		preA[i] = preA[i - 1] + cntA[i];
	for (int i = 1; i <= n; i++)
		cin >> b[i];
	for (int i = 1; i <= n; i++) {
		int x; cin >> x;
		cntC[x]++;
	}
	sufC[MAXV - 1] = cntC[MAXV - 1];
	for (int i = MAXV - 2; i >= 0; i--)
		sufC[i] = sufC[i + 1] + cntC[i];
	ll ans = 0;
	for (int i = 1; i <= n; i++) {
		int v = b[i];
		ll lessA = (v > 0) ? preA[v - 1] : 0;
		ll moreC = (v < MAXV - 1) ? sufC[v + 1] : 0;
		ans += lessA * moreC;
	}
	cout << ans << "\n";
	return 0;
}