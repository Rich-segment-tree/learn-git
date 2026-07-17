//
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
#define tplTp template<typename Tp>
#define il inline
#define cil constexpr inline
// #define int ll
// #define double ldb
constexpr ll p = 1e9 + 7;
constexpr il ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
constexpr ll inv2 = Qpow(2, p - 2), inv3 = Qpow(3, p - 2);
constexpr ll inv6 = Qpow(6, p - 2);
il ll Pow2_1(ll x) {
	return (Qpow(2, x) - 1 + p) % p;
}
ll n;
int q;
const int MAXANS = 1e4;
ll ans[MAXANS + 10];
int main() {
	//File("value");
	cin.tie(nullptr)->sync_with_stdio(false);
	// 与 x 无关，只与整数 p 有关
	cin >> n >> q;
	ans[1] = (1 + Pow2_1(n)) % p * Pow2_1(n) % p * inv2 % p;
	ans[1] = (ans[1] + p) % p;
	ll now = 1, up = std::min(n, 1ll * MAXANS);
	rep(i, 2, up) {
		ans[i] = ans[i - 1];
		ans[i] -= now;
		ll k = n - i + 1;
		//if(k == 1) {
		//	ans[i] -= (now << 1);
		//	continue;
		//}
		ll tmp = ((Qpow(4, k) - 1) % p * inv3 % p) * (now << 1) % p;
		//tmp += (Qpow(2, 2 * k) - 3 * Qpow(2, k) % p + 2) % p * inv6 % p;
		tmp += Qpow(2, 2 * k - 1) * inv3 % p - Qpow(2, k - 1) + 1 * inv3 % p;
		tmp %= p;
		ans[i] = (ans[i] - tmp + p) % p;
		while (ans[i] < 0) ans[i] += p;
		now = (now << 1 | 1) % p;
	}
	// n 层满二叉树节点 i 的左子树之和
	while (q--) {
		ll k; cin >> k;
		str tmp; cin >> tmp;
		//if(ans[k] != LLONG_MIN) {
		//	cout << ans[k] << '\n';
		//	continue;
		//}
		//ll ans = 0;
		//for(ll i = k; i <= n; ++i) {
		//	ll mo = Pow2_1(i);
		//	ll cnt = Qpow(2, i - k);
		//	ll shou = (mo - cnt + 1 + p) % p;
		//	ans += (shou + mo) % p * cnt % p * inv2 % p;
		//	ans %= p;
		//}
		cout << ans[k] << '\n';
	}
	return 0;
}