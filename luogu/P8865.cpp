//[NOIP2022] 种花
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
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
const int MAXN = 1e3 + 10, MAXM = 1e3 + 10, p = 998244353;
int t, id, n, m, c, f;
char a[MAXN][MAXM];
int s[MAXN][MAXM];
ll ansc, ansf;
void Init() {
	Mem(a, 0), Mem(s, 0);
	n = m = c = f = ansc = ansf = 0;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t >> id;
	while (t--) {
		Init();
		cin >> n >> m >> c >> f;
		rep(i, 1, n) rep(j, 1, m) cin >> a[i][j];
		rep(i, 1, n) pre(j, m - 1, 1)
		if (a[i][j] == '1') s[i][j] = 0;
		else if (a[i][j + 1] == '0') s[i][j] = s[i][j + 1] + 1;
		rep(j, 1, m - 1) {
			ll cc = 0, ff = 0;
			rep(i, 1, n) {
				if (a[i][j] == '1') { cc = ff = 0; continue; }
				(ansc += s[i][j] * cc % p) %= p;
				(ansf += ff) %= p;
				(ff = ff + s[i][j] * cc % p) %= p;
				(cc = cc + s[i - 1][j]) %= p;
			}
		}
		cout << c * ansc << ' ' << f * ansf << '\n';
	}
	return 0;
}