//[CSP-S 2021] ���ŷ���
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define ft first
#define sd second
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
const int N = 1e5 + 10;
int n, m, m1, m2;
struct plane {
	int a, b;
	il bool operator < (const plane &x) const {
		return b > x.b;
	}
} p1[N], p2[N];
priority_queue<plane> q1, q2;
int res1[N], res2[N];
il bool cmp(const plane &a, const plane &b) {
	return a.a < b.a;
}
void calc(plane* t, int m, int* res) {
	priority_queue<pii, vector<pii>, greater<pii> > ready;
	priority_queue<int, vector<int>, greater<int> > free;
	rep(i, 1, n) free.push(i);
	rep(i, 1, m) {
		while (!ready.empty() && t[i].a >= ready.top().ft) {
			free.push(ready.top().sd);
			ready.pop();
		}
		if (free.empty()) continue;
		int tmp = free.top();
		free.pop();
		res[tmp]++;
		ready.push(make_pair(t[i].b, tmp));
	}
	for (int i = 1; i <= n; i++) res[i] += res[i - 1];
}
int ans;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> m1 >> m2;
	m = m1 + m2;
	rep(i, 1, m1) cin >> p1[i].a >> p1[i].b;
	rep(i, 1, m2) cin >> p2[i].a >> p2[i].b;
	sort(p1 + 1, p1 + m1 + 1, cmp);
	sort(p2 + 1, p2 + m2 + 1, cmp);
	calc(p1, m1, res1);
	calc(p2, m2, res2);
	rep(i, 0, n) ans = max(ans, res1[i] + res2[n - i]);
	cout << ans;
	return 0;
}
