//[NOIP2002 普及组] 过河卒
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
#define debug(x) cerr<<#x<<'='<<x<<' '
#define sc scanf
#define pr printf

//ifstream is(".in",ios::in);
//ofstream os(".out",ios::out);
//#define cin is
//#define cout os
namespace IO {
#ifndef LOCAL
const int Z = 1 << 20;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,Z,stdin),p1==p2)?EOF:*p1++)
#define flush() (fwrite(obuf,p3-obuf,1,stdout))
#define pc(x) ((p3-obuf<Z)?(*p3++=x):(flush(),p3=obuf,*p3++=x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
il char re(char &c) {do c = gc(); while (isspace(c)); return c;}
il void write(const char c) {pc(c); return;}
il void re(char *c) {char ch; re(ch); do *(c++) = ch; while (!isspace(ch = gc()) && ~ch); return;}
il void write(const char *c) {while (*c)pc(*(c++)); return;}
il str re(str &s) {char ch[100]; re(ch), s = ch; return s;}
il void write(const str s) {int len = s.length(); for (int i = 0; i < len; i++)pc(s[i]); return;}
template<typename t1>il t1 re(t1 &x) {x = 0; bool f(0); char c = gc(); while (!isdigit(c))f ^= (c == '-'), c = gc(); while (isdigit(c))x = (x << 1) + (x << 3) + c - 48, c = gc(); return f ? x = (~x + 1) : x;}
template<typename t1>il void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short Stack[65], top(0); do Stack[++top] = x % 10, x /= 10; while (x); while (top) pc(Stack[top--] + '0'); return;}
template<typename t1, typename ...t2>il void re(t1 &x, t2&...y) {re(x), re(y...); return;}
template<typename t1, typename ...t2>il void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' '), sizeof...(y) ^ 1 ? 0 : pc('\n'); return;}
} using namespace IO;

#define N 30
int n, m;
int hx, hy;
bool can[N][N];
ll dp[N][N];
int main() {
	re(n, m, hx, hy);
	n++, m++, hx++, hy++;
	if (hx + 1 >= 0 && hy + 2 >= 0)
		can[hx + 1][hy + 2] = 1;
	if (hx + 2 >= 0 && hy + 1 >= 0)
		can[hx + 2][hy + 1] = 1;
	if (hx + 1 >= 0 && hy - 2 >= 0)
		can[hx + 1][hy - 2] = 1;
	if (hx + 2 >= 0 && hy - 1 >= 0)
		can[hx + 2][hy - 1] = 1;
	if (hx - 1 >= 0 && hy + 2 >= 0)
		can[hx - 1][hy + 2] = 1;
	if (hx - 2 >= 0 && hy + 1 >= 0)
		can[hx - 2][hy + 1] = 1;
	if (hx - 1 >= 0 && hy - 2 >= 0)
		can[hx - 1][hy - 2] = 1;
	if (hx - 2 >= 0 && hy - 1 >= 0)
		can[hx - 2][hy - 1] = 1;
	can[hx][hy] = 1;
	dp[1][1] = 1;
	rep(i, 1, n)
	rep(j, 1, m)
	if (!can[i][j] && (i != 1 || j != 1))
		dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
	write(dp[n][m]);
	return 0;
}
