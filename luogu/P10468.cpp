//兔子与兔子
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
str s;
const ull base = 257, MAXN = 1e6 + 10;
ull ha[MAXN];
void Hash() {
	ull res = 0;
	for (int i = 0; i < s.size(); ++i) {
		res = res * base + s[i];
		ha[i + 1] = res;
	}
}
int n;
ull Qpow(ull a, ull b) {
	ull res = 1;
	for (; b; a = a * a, b >>= 1)
		if (b & 1) res = res * a;
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> s >> n;
	Hash();
	while (n--) {
		int l1, r1, l2, r2;
		cin >> l1 >> r1 >> l2 >> r2;
		if (r1 - l1 != r2 - l2) {
			cout << "No\n";
			continue;
		}
		ull x = ha[r1] - ha[l1 - 1] * Qpow(base, r1 - l1 + 1);
		ull y = ha[r2] - ha[l2 - 1] * Qpow(base, r2 - l2 + 1);
		cout << (x == y ? "Yes\n" : "No\n");
	}
	return 0;
}