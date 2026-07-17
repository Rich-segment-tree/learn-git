//骑士的工作
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
il void ps(string x) {ll l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
const ll N = 20010;
ll n, m;
ll head[N], big[N];
ll h_max = -1, b_max = -1, cost;
int main() {
	n = r(), m = r();
	for (ll i = 1; i <= n; i++)
		head[i] = r(),
		          h_max = max(h_max, head[i]);
	for (ll i = 1; i <= m; i++)
		big[i] = r(),
		         b_max = max(b_max, big[i]);
	if (b_max < h_max || n > m) {
		ps("you died!"); return 0;
	}
	sort(head + 1, head + n + 1);
	sort(big + 1, big + m + 1);
	ll j = 1;
	for (ll i = 1; i <= n; i++) {
		while (head[i] > big[j])
			j++;
		cost += big[j];
		if (j > m)break;
		j++;
	}
	p(cost);
	return 0;
}
