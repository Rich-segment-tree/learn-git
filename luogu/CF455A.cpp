//Boredom
#include <bits/stdc++.h>
using namespace std;
//dp[i][0/1]表示i选没选
//dp[i][0]=max(dp[i-1][0],dp[i-1][1])
//dp[i][1]=dp[i-1][0]+a[i]*i;
//ans=max(dp[maxa][0],dp[maxa][1]);
#define il inline
#define ll long long
#define re register
const ll O = 104857600; //占10MiB
char buf[O], *p1 = buf, *p2 = buf, obuf[O], *p3 = obuf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
#define putchar(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
il ll re_ll() {re ll s = 0, w = 1; re char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p_ll(x / 10); putchar(x % 10 + 48);}
const ll N = 100010;
ll n, dp[N][2], a[N], maxa;
int main() {
	n = re_ll();
	for (ll i = 1; i <= n; i++) {
		ll x = re_ll();
		maxa = max(maxa, x);
		a[x]++;
	}
	dp[1][0] = 0;
	dp[1][1] = a[1]; //初始化
	for (ll i = 1; i <= maxa; i++) {
		dp[i][0] = max(dp[i - 1][0], dp[i - 1][1]);
		dp[i][1] = dp[i - 1][0] + a[i] * i;
	}
	p_ll(max(dp[maxa][0], dp[maxa][1]));
	fwrite(obuf, p3 - obuf, 1, stdout);
	return 0;
}
