//[COCI 2010/2011 #3] DIFERENCIJA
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
const int N = 3e5 + 10;
ll n, a[N];
ll dp1[N], dp2[N];
ll ans;
deque<ll> d1, d2;
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) {
		cin >> a[i];
	}
	rep(i, 1, n) {
		while (!d1.empty() && a[d1.back()] <= a[i])
			d1.popb();
		while (!d2.empty() && a[d2.back()] >= a[i])
			d2.popb();
		int p = d1.empty() ? 0 : d1.back();
		dp1[i] = dp1[p] + a[i] * (i - p);
		d1.pushb(i);
		int q = d2.empty() ? 0 : d2.back();
		dp2[i] = dp2[q] + a[i] * (i - q);
		d2.pushb(i);
		ans += dp1[i] - dp2[i];
	}
	cout << ans;
	return 0;
}
