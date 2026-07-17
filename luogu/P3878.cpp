//[TJOI2010] 分金币
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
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
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll p = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x > p) x -= p; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += p; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= p; if (x < 0) x += p; }
// #define int ll
// #define double ldb
tplTp using Limit = std::numeric_limits<Tp>;
namespace Random {
static std::mt19937_64 gen(std::random_device{}());
template<typename Tp>
typename std::enable_if<std::is_integral<Tp>::value, Tp>::type generate(Tp min, Tp max) {
	std::uniform_int_distribution<Tp> dist(min, max); // [min, max]
	return dist(gen);
}
template<typename Tp>
typename std::enable_if<std::is_floating_point<Tp>::value, Tp>::type generate(Tp min, Tp max) {
	std::uniform_real_distribution<Tp> dist(min, max); // [min, max)
	return dist(gen);
}
template<typename Tp = int>
Tp Rand(Tp min = Limit<Tp>::min(), Tp max = Limit<Tp>::max()) {
	if (min > max) return generate<Tp>(max, min);
	return generate<Tp>(min, max);
}
template<typename Tp = int>
Tp RandMin(Tp min) { return Rand<Tp>(min, Limit<Tp>::max()); }
template<typename Tp = int>
Tp RandMax(Tp max) { return Rand<Tp>(Limit<Tp>::min(), max); }
} using namespace Random;
const int MAXN = 35;
int T, n, v[MAXN], mid;
ll ans;
const db T0 = 2000;
const db D = 0.998;
const db Tend = 1e-4;
ll SA() {
	ll s1 = 0, s2 = 0;
	ll res = LLONG_MAX;
	rep(i, 1, n) {
		if (i <= mid) s1 += v[i];
		else s2 += v[i];
	}
	db T = T0;
	while (T > Tend) {
		int x = Rand(1, mid);
		int y = Rand(mid + 1, n);
		ll nx = abs((s1 - v[x] + v[y]) - (s2 + v[x] - v[y]));
		ll delta = nx - res;
		if (delta < 0) {
			res = nx;
			s1 = s1 - v[x] + v[y];
			s2 = s2 + v[x] - v[y];
			swap(v[x], v[y]);
		}
		else if (exp(-delta / T) > Rand<db>(0.0, 1.0)) {
			res = nx;
			s1 = s1 - v[x] + v[y];
			s2 = s2 + v[x] - v[y];
			swap(v[x], v[y]);
		}
		T *= D;
	}
	return res;
}
void Solve() {
	cin >> n;
	ans = LLONG_MAX;
	mid = n / 2;
	rep(i, 1, n) { cin >> v[i];}
	if (n == 1) { cout << v[1] << '\n'; return; }
	rep(i, 1, 30) {
		std::random_shuffle(v + 1, v + n + 1);
		Min(ans, SA());
	}
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> T;
	while (T--) Solve();
	return 0;
}