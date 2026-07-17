//[CSP-J2019 江西] 非回文串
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
const int MAXN = 2010;
const ll p = 1e9 + 7;
int n;
char s[MAXN];
int sum[27];
ll Fac(ll n) {
	ll res = 1;
	rep(i, 1, n) res = res * i % p;
	return res;
}
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
ll Inv(ll a) {
	if (a == 0) return 1;
	return Qpow(a, p - 2);
}
ll ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	ans = Fac(n);
	rep(i, 1, n) cin >> s[i];
	rep(i, 1, n)
	++sum[s[i] - 'a'];
	int ji = 0, pos = 26;
	rep(i, 0, 25)
	if (sum[i] & 1)
		++ji, pos = i;
	if (ji > 1) {
		cout << ans;
		return 0;
	}
	ll res;
	if (pos == 26)
		res = Fac(n >> 1) % p;
	else res = Fac(n >> 1) * sum[pos] % p;
	--sum[pos];
	rep(i, 0, 25)
	res = res * Fac(sum[i]) % p * Inv(Fac(sum[i] / 2)) % p;
	ans -= res % p;
	ans = (ans + p) % p;
	cout << ans;
	return 0;
}