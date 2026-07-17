//Two distinct points
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define ll long long
#define re register
const ll O = 104857600; //占10MiB
char buf[O], *p1 = buf, *p2 = buf, obuf[O], *p3 = obuf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
#define putchar(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
il ll re_ll() {re ll s = 0, w = 1; re char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p_ll(x / 10); putchar(x % 10 + 48);}
ll q, l1, r1, l2, r2;
int main() {
	q = re_ll();
	while (q--) {
		l1 = re_ll(), r1 = re_ll();
		l2 = re_ll(), r2 = re_ll();
		ll a = l1, b = l2;
		while (a == b && b <= r2)b++;
		p_ll(a), putchar(' ');
		p_ll(b), putchar('\n');
	}
	fwrite(obuf, p3 - obuf, 1, stdout);
	return 0;
}
