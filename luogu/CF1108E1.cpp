//Array and Segments (Easy version)
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define ll long long
#define re register
const ll O = 104857600, N = 310; //占10MiB
char buf[O], *p1 = buf, *p2 = buf, obuf[O], *p3 = obuf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
#define putchar(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
il ll re_ll() {re ll s = 0, w = 1; re char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p_ll(x / 10); putchar(x % 10 + 48);}
ll n, m, a[N];
ll l[N], r[N];
ll ans = LLONG_MIN, ansnum[N];
il ll chafen(ll x) {
	ll chafen[N] = {0};
	for (ll i = 1; i <= n; i++)
		chafen[i] = a[i] - a[i - 1];
	for (ll i = 1; i <= m; i++)
		if (l[i] <= x && r[i] >= x)
			chafen[r[i] + 1]++, chafen[l[i]]--;
	ll maxn = LLONG_MIN, minn = LLONG_MAX;
	for (ll i = 1; i <= n; i++) {
		chafen[i] += chafen[i - 1];
		maxn = max(maxn, chafen[i]);
		minn = min(minn, chafen[i]);
	}
	return maxn - minn;
}
int main() {
	n = re_ll(), m = re_ll();
	for (ll i = 1; i <= n; i++)
		a[i] = re_ll();
	for (ll i = 1; i <= m; i++)
		l[i] = re_ll(), r[i] = re_ll();
	ll x;
	for (ll i = 1; i <= n; i++) { //枚举最小值
		ll abc = chafen(i);
		if (ans < abc)
			x = i, ans = abc;
	}
	p_ll(ans), putchar('\n');
	ans = 0;
	for (ll i = 1; i <= m; i++)
		if (l[i] <= x && r[i] >= x)
			ansnum[++ans] = i;
	p_ll(ans), putchar('\n');
	for (ll i = 1; i <= ans; i++)
		p_ll(ansnum[i]), putchar(' ');
	fwrite(obuf, p3 - obuf, 1, stdout);
	return 0;
}
