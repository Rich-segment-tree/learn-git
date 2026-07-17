//Divisors of Two Integers
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define ull unsigned long long
#define re register
const long long O = 104857600; //占10MiB
char buf[O], *p1 = buf, *p2 = buf, obuf[O], *p3 = obuf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
#define putchar(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
il ull re_ull() {re ull s = 0; re char c = getchar(); while (c < '0' || c > '9')c = getchar(); while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s;}
il void p_ull(ull x) {if (x >= 10)p_ull(x / 10); putchar(x % 10 + 48);}
ull n, a[200], maxn, maxn2;
bool vis[10010];
int main() {
	cin >> n;
	for (ull i = 1; i <= n; i++)
		a[i] = re_ull(), maxn = max(maxn, a[i]);
	for (ull i = 1; i <= n; i++)
		if (maxn % a[i] == 0 && (!vis[a[i]])) {
			vis[a[i]] = 1;
			a[i] = 0;
		}
	for (ull i = 1; i <= n; i++)
		maxn2 = max(maxn2, a[i]);
	p_ull(maxn2), putchar(' ');
	p_ull(maxn);
	fwrite(obuf, p3 - obuf, 1, stdout);
	return 0;
}
