//[SDOI2006] 线性方程组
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
const int MAXN = 60;
const db EPS = 1e-6;
db a[MAXN][MAXN];
int n, m;
template<typename Tp>
bool Equal(Tp x, Tp y) {
	return abs(x - y) < EPS;
}
int rank1, rank2;
// rank1：系数矩阵中非零行的数量（主元的数量）。
// rank2：增广矩阵的秩。若存在 “系数全为 0 但常数项非 0” 的行（矛盾行），则rank2 = rank1 + 1。
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	m = n + 1;
	rep(i, 1, n) rep(j, 1, m) cin >> a[i][j];
	rank1 = rank2 = 0;
	int col = 1;
	rep(i, 1, n) {
		if (col > n) break;
		int max_row = i;
		rep(j, i, n) {
			if (abs(a[j][col]) > abs(a[max_row][col]))
				max_row = j;
		}
		if (Equal(a[max_row][col], 0.0)) {
			++col;
			--i;
			continue;
		}
		std::swap(a[max_row], a[i]);
		db div = a[i][col];
		pre(j, m, 1) // i 行系数化 1
		a[i][j] /= div;
		rep(j, 1, n) {
			if (j == i || Equal(a[j][col], 0.0)) continue;
			db tmp = a[j][col];
			rep(k, 1, m)
			a[j][k] -= a[i][k] * tmp;
		}
		++rank1;
		++col;
	}
	rank2 = rank1;
	rep(i, 1, n) {
		bool all0 = true;
		rep(j, 1, n) {
			if (!Equal(a[i][j], 0.0)) {
				all0 = false;
				break;
			}
		}
		if (all0 && !Equal(a[i][m], 0.0)) {
			rank2++;
			break;
		}
	}
	if (rank1 < rank2) cout << -1 << '\n';
	else if (rank1 < n) cout << 0 << '\n';
	else {
		rep(i, 1, n) {
			cout << "x" << i << '=' << std::fixed << std::setprecision(2) << a[i][m] << '\n';
		}
	}
	return 0;
}