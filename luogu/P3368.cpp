//【模板】树状数组 2
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
const ll O = 1 << 21;
char buf[O], *p1 = buf, *p2 = buf, obuf[O], *p3 = obuf;
#define gc() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
#define pc(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
#define write fwrite(obuf,p3-obuf,1,stdout);

il ll re() {ll s = 0, w = 1; char c = gc(); while (!isdigit(c)) {if (c == '-')w = -1; c = gc();} while (isdigit(c)) {s = (s << 1) + (s << 3) + c - 48; c = gc();} return s * w;}
il void p(ll x) {if (x < 0) {pc('-'); x = -x;} if (x >= 10)p(x / 10); pc(x % 10 + 48);}

const ll N = 1000010;
ll n, q;
ll a[N];
ll tree[N];

il ll lowbit(ll x) {
	return x & (-x);
}

il void add(ll x, ll k) { //给x加上k
	while (x <= n) {
		tree[x] += k;
		x += lowbit(x);
	}
}

il ll sum(ll x) { //1~x;
	ll s = 0;
	while (x) {
		s += tree[x];
		x -= lowbit(x);
	}
	return s;
}

int main() {
	n = re(), q = re();
	for (ll i = 1; i <= n; i++)
		a[i] = re(), add(i, a[i] - a[i - 1]);
	while (q--) {
		ll opt = re();
		if (opt == 1) {
			ll l = re(), r = re(), x = re();
			add(l, x);
			add(r + 1, -x);
		}
		else {
			ll x = re();
			p(sum(x)), pc('\n');
		}
	}
	write
	return 0;
}
