//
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

int T;
const double pi = 3.141593;
int main() {
	re(T);
	if (T == 1)
		writes("I love Luogu!");
	else if (T == 2)
		write(6, 4);
	else if (T == 3)
		cout << "3\n12\n2";
	else if (T == 4)
		writes("166.667");
	else if (T == 5)
		write(15);
	else if (T == 6)
		cout << sqrt(36 + 81);
	else if (T == 7)
		cout << "110\n90\n0";
	else if (T == 8)
		cout << pi * 10 << endl << pi * 25 << endl << 4 / 3.0 * pi * 125;
	else if (T == 9)
		write(22);
	else if (T == 10)
		write(9);
	else if (T == 11)
		cout << 100 * 1.0 / 3;
	else if (T == 12)
		cout << "13\nR";
	else if (T == 13)
		cout << int(pow(4 / 3.0 * pi * (4 * 4 * 4 + 10 * 10 * 10), 1.0 * 1 / 3));
	else if (T == 14)
		cout << 50;
	#ifndef LOCAL
	flush;
	#endif
	return 0;
}

