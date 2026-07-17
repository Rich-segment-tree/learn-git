//¡¾Ä£°å¡¿µ¥µ÷Õ»
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
const int N = 3e6 + 10;
int n, a[N];
int ans[N];
stack<int> s;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n;
	rep(i, 1, n) cin >> a[i];
	pre(i, n, 1) {
		while (!s.empty() && a[s.top()] <= a[i]) s.pop();
		ans[i] = s.empty() ? 0 : s.top();
		s.push(i);
	}
	rep(i, 1, n) cout << ans[i] << ' ';
	return 0;
}
