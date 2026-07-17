//深さ優先探索
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il char read_char() {char c = getchar(); while (c == ' ' || c == '\n' || c == '\t' || c == '\r')c = getchar(); return c;}
il void print_str(string x) {ll l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
ll n, m, bx, by;
ll zx[4] = {1, -1, 0, 0};
ll zy[4] = {0, 0, -1, 1};
char mp[510][510];
bool vis[510][510];
il bool dfs(ll x, ll y) {
	vis[x][y] = 1;
	if (mp[x][y] == 'g') {
		print_str("Yes");
		exit(0);
	}
	for (ll i = 0; i < 4; i++) {
		x += zx[i], y += zy[i];
		if (x > 0 && x <= n && y > 0 && y <= m && mp[x][y] != '#' && !vis[x][y] && dfs(x, y))
			return 1;
		x -= zx[i], y -= zy[i];
	}
	return 0;
}
int main() {
	n = read_ll(); m = read_ll();
	for (ll i = 1; i <= n; i++)
		for (ll j = 1; j <= m; j++) {
			mp[i][j] = read_char();
			if (mp[i][j] == 's')
				bx = i, by = j, vis[i][j] = 1;
		}
	if (dfs(bx, by))
		print_str("Yes");
	else
		print_str("No");
	return 0;
}
