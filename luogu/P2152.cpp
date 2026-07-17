//SuperGCD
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

#define N 10010
const int base = 1e8; //����
char c[N];
struct Int {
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
		//	num[0]=0;
		//	char c=gc();
		//	while(c<'0'||c>'9')
		//	c=gc();
		//	while(c>='0'&&c<='9')
		//	num[++num[0]]=(c-'0'),c=gc();
		//	reverse(num+1,num+num[0]+1);
		scanf("%s", c);
		int lenc = strlen(c);
		num[0] = 1;
		for (int r = lenc - 1, l = 0; r >= 0; r = l - 1) {
			l = r - 8 + 1;
			if (l < 0)
				l = 0;
			for (int i = l; i <= r; i++)
				num[num[0]] = (num[num[0]] * 10) + (c[i] - '0');
			num[0]++;
		}
		num[0]--;
		return;
	}
	il void write() {
		//��ѹλ
		//	for(int i=num[0];i>=1;i--)
		//	pc(num[i]+'0');
		//	pc('\n');
		while (num[0] && !num[num[0]])
			num[0]--;
		printf("%d", num[num[0]]);
		for (int i = num[0] - 1; i >= 1; i--)
			printf("%08d", num[i]);
		printf("\n");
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
il Int operator - (const Int &a, const Int &b) {
	Int c;
	c.num[0] = max(a.num[0], b.num[0]);
	int jiewei = 0;
	for (int i = 1; i <= c.num[0]; i++) {
		c.num[i] = a.num[i] - b.num[i] - jiewei;
		if (c.num[i] < 0)
			c.num[i] += base, jiewei = 1;
		else
			jiewei = 0;
	}
	while (c.num[0] > 1 && !c.num[c.num[0]])
		c.num[0]--;
	return c;
}
il Int operator * (const Int &a, const Int &b) {
	Int c;
	c.num[0] = a.num[0] + b.num[0];
	for (int i = 1; i <= a.num[0]; i++)
		for (int j = 1; j <= b.num[0]; j++) {
			c.num[i + j - 1] += a.num[i] * b.num[j];
			c.num[i + j] += c.num[i + j - 1] / base;
			c.num[i + j - 1] %= base;
		}
	while (c.num[0] > 1 && !c.num[c.num[0]])
		c.num[0]--;
	return c;
}
il Int operator / (const Int &a, int k) {
	Int c;
	c.num[0] = a.num[0];
	int x = 0;
	for (int i = a.num[0]; i >= 1; i--) {
		x = x * base + a.num[i];
		c.num[i] = x / k;
		x %= k;
	}
	while (c.num[0] > 1 && !c.num[c.num[0]])
		c.num[0]--;
	return c;
}
il bool operator < (const Int &a, const Int &b) {
	if (a.num[0] != b.num[0])
		return a.num[0] < b.num[0];
	for (int i = a.num[0]; i >= 1; i--)
		if (a.num[i] != b.num[i])
			return a.num[i] < b.num[i];
	return 0;
}
il bool operator > (const Int &a, const Int &b) {
	return b < a;
}
il Int GCD(Int a, Int b) {
	if (a < b)
		swap(a, b);
	int r = 0; //2�Ĵ���
	while (b > 0) {
		if (a.num[1] % 2 == 0 && b.num[1] % 2 == 0)
			a = a / 2, b = b / 2, r++;
		else if (a.num[1] % 2 == 0 && b.num[1] % 2 != 0)
			a = a / 2;
		else if (a.num[1] % 2 != 0 && b.num[1] % 2 == 0)
			b = b / 2;
		else
			a = (a - b) / 2;
		if (a < b)
			swap(a, b);
	}
	for (int i = 1; i <= r; i++)
		a = a * 2;
	return a;
}
int main() {
	a.re();
	b.re();
	Int c = GCD(a, b);
	c.write();
	#ifndef LOCAL
	flush;
	#endif
	return 0;
}
