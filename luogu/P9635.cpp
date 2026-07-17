//「yyOI R1」youyou 的异或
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
int t, n;
void Solve() {
	cin >> n;
	if (n == 1) {
		cout << "1\n"; return;
	}
	if (n == 2) {
		cout << "3 1\n"; return;
	}
	if (n == 3) {
		cout << "-1\n"; return;
	}
	if (n == 5) {
		cout << "1 4 5 3 6\n"; return;
	}
	if (n % 4 == 0) {
		rep(i, 1, n)
		cout << i << ' ';
		cout << '\n';
		return;
	}
	if (n % 4 == 1) {
		rep(i, 2, n + 2) {
			if (i == n - 1) continue;
			cout << i << ' ';
		}
		cout << '\n';
		return;
	}
	if (n % 4 == 2) {
		rep(i, 1, n + 1) {
			if (i == n) continue;
			cout << i << ' ';
		}
		cout << '\n';
		return;
	}
	if (n % 4 == 3) {
		rep(i, 2, n + 2) {
			if (i == n) continue;
			cout << i << ' ';
		}
		cout << '\n';
		return;
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t;
	while (t--)
		Solve();
	return 0;
}