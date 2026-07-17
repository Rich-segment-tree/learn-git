//Patrik ÒôÀÖ»áµÄµÈ´ı
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define ft first
#define sd second
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define int ll
const int N = 5e5 + 10;
int n, a[N];
int ans;
stack<pii> s;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n;
	rep(i, 1, n) cin >> a[i];
	rep(i, 1, n) {
		pii p(a[i], 1);
		while (!s.empty() && s.top().ft <= a[i]) {
			ans += s.top().sd;
			if (s.top().ft == a[i]) p.sd += s.top().sd;
			s.pop();
		}
		if (!s.empty()) ++ans;
		s.push(p);
	}
	cout << ans;
	return 0;
}
