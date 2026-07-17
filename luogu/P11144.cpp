//「SFMOI Round I」Strange Madoka Game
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
const ll p1 = 4e8, p2 = p1 - 1, p1p2 = p1 * p2;
int t;
void Solve() {
	ll r1, r2;
	cout << "? " << p1 << std::endl;
	cin >> r1;
	cout << "? " << p2 << std::endl;
	cin >> r2;
	ll ans = (r2 - r1) * p1 % p1p2 + r1 % p1p2;
	while (ans < 0) ans += p1p2;
	cout << "! " << ans << std::endl;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t;
	while (t--) Solve();
	return 0;
}