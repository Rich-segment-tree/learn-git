//校门外的树（增强版）
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
//const ll O=1<<20;
//char buf[O],*p1=buf,*p2=buf,obuf[O],*p3=obuf;
//#define gc() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
//#define pc(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
//#define write fwrite(obuf,p3-obuf,1,stdout);
#define gc() getchar()
#define pc(x) putchar(x)

il ll re() {ll s = 0, w = 1; char c = gc(); while (!isdigit(c)) {if (c == '-')w = -1; c = gc();} while (isdigit(c)) {s = (s << 1) + (s << 3) + c - 48; c = gc();} return s * w;}
il void p(ll x) {if (x < 0) {pc('-'); x = -x;} if (x >= 10)p(x / 10); pc(x % 10 + 48);}

const ll N = 10010;
ll l, n;
ll tree[N];//0没有，1树，2树苗
ll ans1, ans2;
int main() {
	l = re(), n = re();
	for (ll i = 0; i <= l; i++)
		tree[i] = 1;
	while (n--) {
		ll opt = re();
		if (opt == 0) {
			ll a = re(), b = re();
			for (ll i = a; i <= b; i++) {
				if (tree[i] == 2)
					ans2++;
				tree[i] = 0;
			}
		}
		else {
			ll c = re(), d = re();
			for (ll i = c; i <= d; i++)
				if (tree[i] == 0)
					tree[i] = 2;
		}
	}
	for (ll i = 0; i <= l; i++)
		if (tree[i] == 2)
			ans1++;
	p(ans1), pc('\n');
	p(ans2);
	//	write
	return 0;
}
