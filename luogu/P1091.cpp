//[NOIP 2004 提高组] 合唱队形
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
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const int N = 110;
int n, a[N];
int dp1[N], dp2[N];
int ans;
deque<int> de;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) {
		cin >> a[i];
	}
	rep(i, 1, n) {
		rep(j, 0, i - 1) {
			if (a[j] < a[i])
				dp1[i] = max(dp1[i], dp1[j] + 1);
		}
	}
	pre(i, n, 1) {
		pre(j, n + 1, i + 1) {
			if (a[j] < a[i])
				dp2[i] = max(dp2[i], dp2[j] + 1);
		}
	}
	rep(i, 1, n) {
		ans = max(ans, dp1[i] + dp2[i] - 1);
	}
	cout << n - ans;
	return 0;
}
