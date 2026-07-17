//[ABC029C] Brute-force Attack
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_str(string x) {ll l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
ll n;
il void dfs(ll cen, string x) {
	if (cen == n) {
		print_str(x);
		putchar('\n');
		return;
	}
	dfs(cen + 1, x + 'a');
	dfs(cen + 1, x + 'b');
	dfs(cen + 1, x + 'c');
}
int main() {
	n = read_ll();
	dfs(0, "");
	return 0;
}
