//A+B Problem���߾���
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define pre(i,x,y) for(int i=(x);i>=(y);i--)
#define average(x,y) (((x)&(y))+(((x)^(y))>>1))
#define pow2(x) ((((x)&((x)-1))==0)&&((x)!=0))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define sc scanf
#define pr printf

#ifndef LOCAL
const int Z = 1 << 20;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,Z,stdin),p1==p2)?EOF:*p1++)
#define flush fwrite(obuf,p3-obuf,1,stdout)
#define pc(x) ((p3-obuf<Z)?(*p3++=x):(flush,p3=obuf,*p3++=x))
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
//ifstream is(".in",ios::in);
//ofstream os("out",ios::out);
//#define cin is
//#define cout os

il void re(char &x) {do x = gc(); while (isspace(x)); return;}
il void writes(str x) {int len = x.length(); for (int i = 0; i < len; i++) pc(x[i]); return;}
template<typename t1>il void re(t1 &x) {x = 0; t1 w = 1; char c = gc(); while (!isdigit(c)) {if (c == '-')w = -1; c = gc();} while (isdigit(c))x = (x << 1) + (x << 3) + c - 48, c = gc(); ~w ? 0 : x = (~x + 1); return;}
template<typename t1>il void write(t1 x) {if (x < 0)pc('-'), x = (~x + 1); if (x > 9)write(x / 10); pc(x % 10 + 48); return;}
template<typename t1, typename ...t2>il void re(t1 &x, t2&...y) {re(x), re(y...); return;}
template<typename t1, typename ...t2>il void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' '), sizeof...(y) ^ 1 ? 0 : pc('\n'); return;}

const int base = 10;
#define N 505

struct Int { //�߾���
	int num[N];

	Int(int x = 0): num() {
		for (int i = x; i; i /= base)
			num[++num[0]] = i % base;
		if (!num[0])
			num[0]++;
	}
	il void init() {
		memset(num, 0, sizeof(num));
		return;
	}
	il void re() {
		//��ѹλ
		num[0] = 0;
		char c = gc();
		while (c < '0' || c > '9')
			c = gc();
		while (c >= '0' && c <= '9')
			num[++num[0]] = (c - '0'), c = gc();
		reverse(num + 1, num + num[0] + 1);
		return;
	}
	il void write() {
		//��ѹλ
		for (int i = num[0]; i >= 1; i--)
			pc(num[i] + '0');
		pc('\n');
		return;
	}
} a, b;
il Int operator + (const Int &a, const Int &b) {
	Int c;
	c.num[0] = max(a.num[0], b.num[0]);
	for (int i = 1; i <= c.num[0]; i++) {
		c.num[i] += a.num[i] + b.num[i];
		c.num[i + 1] += c.num[i] / base;
		c.num[i] %= base;
	}
	if (c.num[c.num[0] + 1])
		c.num[0]++;
	return c;
}
int main() {
	a.re();
	b.re();
	Int c = a + b;
	c.write();
	#ifndef LOCAL
	flush;
	#endif
	return 0;
}

