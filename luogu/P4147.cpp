//玉蟾宫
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
const int N = 1e3 + 10;
int n, m;
int a[N][N];
int ans;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	rep(i, 1, n)
	rep(j, 1, m) {
		char c;
		cin >> c;
		if (c == 'R') a[i][j] = 0;
		if (c == 'F') a[i][j] = a[i - 1][j] + 1;
	}
	rep(i, 1, n) {
		stack<pii> stk;
		rep(j, 1, m) {
			int k = 0;
			while (!stk.empty() && stk.top().ft >= a[i][j]) {
				k += stk.top().sd;
				ans = max(ans, stk.top().ft * k);
				stk.pop();
			}
			stk.push({a[i][j], k + 1});
		}
		int k = 0;
		while (!stk.empty()) {
			k += stk.top().sd;
			ans = max(ans, stk.top().ft * k);
			stk.pop();
		}
	}
	cout << ans * 3;
	return 0;
}
