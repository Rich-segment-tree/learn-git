//【模板】线性筛素数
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

#define N 100000010
int n, q;
bool not_prime[N];
int prime[N];
il void make_prime() {
	prime[0] = 0;
	not_prime[1] = 1;
	for (int i = 2; i <= n; i++) {
		if (!not_prime[i])
			prime[++prime[0]] = i;
		for (int j = 1; j <= prime[0] && i * prime[j] <= n; j++) {
			not_prime[i * prime[j]] = 1;
			if (i % prime[j] == 0)
				break;
		}
	}
}
int main() {
	re(n, q);
	make_prime();
	while (q--) {
		int a;
		re(a);
		write(prime[a]), pc('\n');
	}
	#ifndef LOCAL
	flush;
	#endif
	return 0;
}
