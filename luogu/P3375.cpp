//【模板】KMP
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
//#define int ll
//#define double ldb
const int N = 1e6 + 10;
char s1[N], s2[N];
int nxt[N];
int n, m;
void Kmp() {
	for (int i = 2, j = 0; i <= m; ++i) {
		while (j != 0 && s2[i] != s2[j + 1]) j = nxt[j];
		if (s2[i] == s2[j + 1]) ++j;
		nxt[i] = j;
	}
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> (s1 + 1) >> (s2 + 1);
	n = strlen(s1 + 1);
	m = strlen(s2 + 1);
	Kmp();
	for (int i = 1, j = 0; i <= n; ++i) {
		while (j && s1[i] != s2[j + 1]) j = nxt[j];
		if (s1[i] == s2[j + 1]) ++j;
		if (j == m) {
			cout << i - m + 1 << '\n';
			j = nxt[j];
		}
	}
	rep(i, 1, m) {
		cout << nxt[i] << ' ';
	}
	return 0;
}
