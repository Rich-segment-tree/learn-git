//良好的感觉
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
const int N = 1e5 + 10;
int n;
ll a[N], l[N], r[N], s[N];
ll ans;
deque<int> de;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) {
		cin >> a[i];
		s[i] = s[i - 1] + a[i];
	}
	de.pushb(0);
	rep(i, 1, n) {
		while (!de.empty() && a[de.back()] >= a[i])
			de.popb();
		l[i] = de.back() + 1;
		de.pushb(i);
	}
	while (!de.empty())
		de.popb();
	de.pushb(n + 1);
	pre(i, n, 1) {
		while (!de.empty() && a[de.back()] >= a[i])
			de.popb();
		r[i] = de.back() - 1;
		de.pushb(i);
	}
	while (!de.empty()) {
		l[de.back()] = 0;
		de.popb();
	}
	rep(i, 1, n) {
		ans = max(ans, (s[r[i]] - s[l[i] - 1]) * a[i]);
	}
	cout << ans;
	return 0;
}
