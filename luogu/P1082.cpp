//[NOIP 2012 提高组] 同余方程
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

void Exgcd(ll a, ll b, ll &x, ll &y) {
	if (b == 0) x = 1, y = 0;
	else Exgcd(b, a % b, y, x), y -= a / b * x;
}
ll a, b;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	ll x, y;
	cin >> a >> b;
	Exgcd(a, b, x, y);
	x = (x % b + b) % b;
	cout << x;
	return 0;
}