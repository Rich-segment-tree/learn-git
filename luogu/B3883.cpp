//[��Ϣ��δ�� 2015] �����������ǿ�棩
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
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const ll p = 20091119, MAXN = 110;
char x[MAXN];
ll a[MAXN], n;
ll ans;
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
ll dp[MAXN];
ll tmp[MAXN], tot;
bool check() {
	for (int i = tot, j = n / 2 + (n & 1); i && j; --i, --j) {
		if (tmp[i] > a[j]) return false;
		if (tmp[i] < a[j]) return true;
	}
	return true;
}
ll Dfs(ll pos, bool limit) {
	if (pos == n / 2) {
		if (!limit) return 1;
		else return check();
	}
	if (!limit && dp[pos] != -1) return dp[pos];
	int up = limit ? a[pos] : 9;
	ll res = 0;
	rep(i, 0, up) {
		if (pos == n && i == 0) continue;
		tmp[++tot] = i;
		(res += Dfs(pos - 1, limit && (i == up))) %= p;
		--tot;
	}
	return !limit ? dp[pos] = res : res;
}
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> x + 1;
	n = std::strlen(x + 1);
	int len = 0;
	if (n == 1) {
		cout << x[0] - '0';
		return 0;
	}
	rep(i, 1, n - 1)
	(ans += Qpow(10, (i + 1) / 2 - 1) * 9 % p) %= p;
	rep(i, 1, n)
	a[++len] = x[n - i + 1] - '0';
	Mem(dp, -1);
	(ans += Dfs(n, true)) %= p;
	cout << ans;
	return 0;
}