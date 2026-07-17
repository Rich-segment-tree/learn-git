//猜数（IO交互版）
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int l = 1, r = 1e9;
	while (l <= r) {
		int mid = (l + r) >> 1;
		cout << mid << '\n' << std::flush;
		int opt;
		cin >> opt;
		if (opt == 0) break;
		if (opt == 1) r = mid - 1;
		if (opt == -1) l = mid + 1;
	}
	return 0;
}