//Nice Garland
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
string s1, s, anss;
int main() {
	n = re_ll();
	s1 = rs();
	if (n < 3) {
		s = s1;
		if (n == 2 && s[0] == s[1]) {
			if (s[0] == 'B' || s[0] == 'G')
				s[1] = 'R';
			else s[1] = 'B';
			ans++;
		}
		p_ll(ans), putchar('\n');
		ps(s);
		fwrite(obuf, p3 - obuf, 1, stdout);
		return 0;
	}
	ans = n + 1;
	for (ll i = 1; i <= 6; i++) {
		ll sum = 0;
		s = s1;
		if (i == 1) { //BGR
			if (s[0] != 'B')s[0] = 'B', sum++;
			if (s[1] != 'G')s[1] = 'G', sum++;
			if (s[2] != 'R')s[2] = 'R', sum++;
		}
		if (i == 2) { //BRG
			if (s[0] != 'B')s[0] = 'B', sum++;
			if (s[1] != 'R')s[1] = 'R', sum++;
			if (s[2] != 'G')s[2] = 'G', sum++;
		}
		if (i == 3) { //GBR
			if (s[0] != 'G')s[0] = 'G', sum++;
			if (s[1] != 'B')s[1] = 'B', sum++;
			if (s[2] != 'R')s[2] = 'R', sum++;
		}
		if (i == 4) { //GRB
			if (s[0] != 'G')s[0] = 'G', sum++;
			if (s[1] != 'R')s[1] = 'R', sum++;
			if (s[2] != 'B')s[2] = 'B', sum++;
		}
		if (i == 5) { //RBG
			if (s[0] != 'R')s[0] = 'R', sum++;
			if (s[1] != 'B')s[1] = 'B', sum++;
			if (s[2] != 'G')s[2] = 'G', sum++;
		}
		if (i == 6) { //RGB
			if (s[0] != 'R')s[0] = 'R', sum++;
			if (s[1] != 'G')s[1] = 'G', sum++;
			if (s[2] != 'B')s[2] = 'B', sum++;
		}
		for (ll j = 3; j < n; j++)
			if (s[j] != s[j - 3])
				sum++, s[j] = s[j - 3];
		if (sum < ans)
			ans = sum, anss = s;
	}
	p_ll(ans), putchar('\n');
	ps(anss);
	fwrite(obuf, p3 - obuf, 1, stdout);
	return 0;
}
