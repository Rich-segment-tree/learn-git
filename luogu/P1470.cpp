//
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
const int N = 210, M = 2e5 + 10;
//#define int ll
//#define double ldb
int n, m;
str p[N], s, x;
int nxt[15];
bool pl[N][M];
bool dp[M];
void Kmp(int x) {
	Mem(nxt, 0);
	int l = p[x].length() - 1;
	for (int i = 2, j = 0; i <= l; ++i) {
		while (j && p[x][i] != p[x][j + 1]) j = nxt[j];
		if (p[x][i] == p[x][j + 1]) ++j;
		nxt[i] = j;
	}
	for (int i = 1, j = 0; i <= m; ++i) {
		while (j && s[i] != p[x][j + 1]) j = nxt[j];
		if (s[i] == p[x][j + 1]) ++j;
		if (j == l) {
			pl[x][i] = true;
			j = nxt[j];
		}
	}
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	while ((++n, cin >> p[n]) && p[n] != ".")
		p[n] = '#' + p[n];
	--n;
	while (cin >> x)
		s += x;
	m = s.length();
	s = '#' + s;
	dp[0] = 1;
	rep(i, 1, n) {
		Kmp(i);
	}
	//	rep(i, 1, n) {
	//	rep(j, 1, m) {
	//	if(pl[i][j]) {
	//	cerr << i <<' ' << j << '\n';
	//	}
	//	}
	//	}
	rep(i, 1, m) {
		rep(j, 1, n) {
			if (pl[j][i])
				dp[i] |= dp[i - p[j].length() + 1];
		}
	}
	pre(i, m, 0) {
		if (dp[i]) {
			cout << i;
			return 0;
		}
	}
	return 0;
}
