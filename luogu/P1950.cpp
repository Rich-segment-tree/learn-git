//长方形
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
int h[N][N], l[N][N], r[N][N];
ll ans;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	rep(i, 1, n)
	rep(j, 1, m) {
		char c;
		cin >> c;
		if (c == '.') h[i][j] = h[i - 1][j] + 1;
		if (c == '*') h[i][j] = 0;
	}
	rep(i, 1, n) {
		stack<int> stk;
		pre(j, m, 1) {
			while (!stk.empty() && h[i][j] <= h[i][stk.top()]) {
				l[i][stk.top()] = j;
				stk.pop();
			}
			stk.push(j);
		}
		while (!stk.empty()) {
			l[i][stk.top()] = 0;
			stk.pop();
		}
		rep(j, 1, m) {
			while (!stk.empty() && h[i][j] < h[i][stk.top()]) {
				r[i][stk.top()] = j;
				stk.pop();
			}
			stk.push(j);
		}
		while (!stk.empty()) {
			r[i][stk.top()] = m + 1;
			stk.pop();
		}
		//	rep(j, 1, m) cout << r[i][j] << ' ';
		//	cout << '\n';
		rep(j, 1, m)
		ans += (j - l[i][j]) * (r[i][j] - j) * h[i][j];
	}
	cout << ans;
	return 0;
}
