//逆序对
#include <map>
#include <cstdio>
#include <algorithm>
using namespace std;
#define ll long long
#define il inline
const ll N = 500001;
ll n, a[N], b[N], tree[N], ans;
map<ll, ll>mapp;
il ll read_ll() {
	ll s = 0, w = 1; char ch = getchar();
	while (ch < '0' || ch > '9') {if (ch == '-')w = -1; ch = getchar();}
	while (ch >= '0' && ch <= '9') {s = (s << 1) + (s << 3) + ch - 48; ch = getchar();}
	return s * w;
}
il void print_ll(ll x) {
	if (x < 0) {putchar('-'); x = -x;}
	if (x >= 10)print_ll(x / 10);
	putchar(x % 10 + 48);
}
il ll lowbit(ll x) {
	return x & -x;
}
il void add(ll a, ll value) {
	if (a == 0)
		return;
	for (; a <= n; a += lowbit(a))
		tree[a] += value;
}
il ll ask(ll x) {
	ll ans = 0;
	for (; x; x -= lowbit(x))
		ans += tree[x];
	return ans;
}
int main() {
	n = read_ll();
	for (ll i = 1; i <= n; i++)
		a[i] = b[i] = read_ll();
	sort(b + 1, b + n + 1);
	for (ll i = 1; i <= n; i++)
		mapp[b[i]] = i;
	for (int i = n; i >= 1; i--) {
		add(mapp[a[i]], 1);
		ans += ask(mapp[a[i]] - 1);
	}
	print_ll(ans);
	return 0;
}
