//琪露诺
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const int N = 4e5 + 10;
int n, l, r;
int a[N], dp[N];
int ans = INT_MIN;
deque<int> de;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> l >> r;
	rep(i, 1, n) dp[i] = INT_MIN;
	dp[0] = 0;
	rep(i, 0, n) cin >> a[i];
	rep(i, l, n) {
		while (!de.empty() && de.front() < i - r)
			de.popf();
		while (!de.empty() && dp[de.front()] < dp[i - l])
			de.popb();
		de.pushb(i - l);
		dp[i] = dp[de.front()] + a[i];
		if (i + r > n)
			ans = max(ans, dp[i]);
	}
	cout << ans;
	return 0;
}
