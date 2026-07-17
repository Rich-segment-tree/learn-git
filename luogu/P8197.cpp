//[传智杯 #4 决赛] 排排队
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
const int MAXN = 1e3 + 10;
int t, n, a[MAXN], b[MAXN];
int aa[MAXN], bb[MAXN];
void Solve() {
	cin >> n;
	rep(i, 1, n) cin >> a[i], aa[i] = a[i];
	rep(i, 1, n) cin >> b[i], bb[i] = b[i];
	std::sort(aa + 1, aa + n + 1);
	std::sort(bb + 1, bb + n + 1);
	rep(i, 1, n)
	if (aa[i] != bb[i]) {
		cout << "NO\n";
		return;
	}
	cout << "YES\n";
	rep(i, 1, n) {
		if (a[i] == b[i]) continue;
		rep(j, i + 1, n) {
			if (a[j] != b[i]) continue;
			pre(k, j, i + 1) {
				std::swap(a[k], a[k - 1]);
				cout << k << ' ' << k - 1 << '\n';
			}
			break;
		}
	}
	cout << "0 0\n";
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t;
	while (t--)
		Solve();
	return 0;
}