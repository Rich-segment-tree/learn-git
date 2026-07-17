//[THUPC 2017] 玩游戏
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
ll a, b;
ll n;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> a >> b;
	while (n * (n + 1) < 2 * (a + b)) ++n;
	if (n * (n + 1) > 2 * (a + b)) {
		cout << "No";
		return 0;
	}
	cout << n << ' ';
	pre(i, n, 1) {
		if (a >= i) {
			cout << i;
			a -= i;
			if (a > 0) cout << ' ';
		}
		if (a == 0) return 0;
	}
	return 0;
}