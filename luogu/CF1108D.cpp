//Diverse Garland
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
il string rs() {re char a = getchar(); string c = ""; while (a == ' ' || a == '\n' || a == '\t' || a == '\r')a = getchar(); while (a != ' ' && a != '\n' && a != '\t' && a != '\r') {c += a; a = getchar();} return c;}
il void p_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p_ll(x / 10); putchar(x % 10 + 48);}
il void ps(string x) {re int l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
ll n, ans;
string s;
il char choose(ll x) {
	bool rbg[4] = {0, 0, 0, 0};
	if (s[x - 1] == 'R' || s[x + 1] == 'R')rbg[1] = 1;
	if (s[x - 1] == 'B' || s[x + 1] == 'B')rbg[2] = 1;
	if (s[x - 1] == 'G' || s[x + 1] == 'G')rbg[3] = 1;
	if (rbg[1] && rbg[2])return 'G';
	if (rbg[1] && rbg[3])return 'B';
	if (rbg[3] && rbg[2])return 'R';
	if (rbg[1])return 'G';
	if (rbg[2])return 'R';
	if (rbg[3])return 'B';
}
int main() {
	n = re_ll();
	s = rs();
	for (ll i = 1; i < n; i++) {
		if (s[i] != s[i - 1])continue;
		ans++;
		s[i] = choose(i);
	}
	p_ll(ans), putchar('\n');
	ps(s);
	fwrite(obuf, p3 - obuf, 1, stdout);
	return 0;
}
