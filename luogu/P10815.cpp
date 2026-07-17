//【模板】快速读入
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
namespace IO {
#ifndef LOCAL
const int Z = 1 << 20;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Z, stdin), p1 == p2) ? EOF : *p1++)
#define flush() (fwrite(obuf, p3-obuf, 1, stdout))
#define pc(x) ((p3-obuf < Z) ? (*p3++ = x) : (flush(), p3 = obuf , *p3++ = x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
char re(char &c) {do c = gc(); while (isspace(c)); return c;}
void write(const char c) {pc(c);}
void re(char *c) {char ch; re(ch); do *(c++) = ch; while (!isspace(ch = gc())); *c = '\0';}
void write(const char *c) {while (*c) pc(*(c++));}
str re(str &s) {char ch[100]; re(ch), s = ch; return s;}
void write(const str s) {int len = s.length(); for (int i = 0; i < len; ++i) pc(s[i]);}
template<typename t1>t1 re(t1 &x) {x = 0; bool f = false; char c = gc(); while (!isdigit(c)) f ^= (c == '-'), c = gc(); while (isdigit(c)) x = (x << 1) + (x << 3) + c - '0', c = gc(); return f ? x = -x : x;}
template<typename t1>void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short Stack[65], top = 0; do Stack[++top] = x % 10, x /= 10; while (x > 0); while (top) pc(Stack[top--] + '0');}
template<typename t1, typename ...t2>void re(t1 &x, t2 &...y) {re(x), re(y...);}
template<typename t1, typename ...t2>void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' ');}
};
int n, x, ans;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	IO::re(n);
	while (n--)
		ans += IO::re(x);
	IO::write(ans);
	return 0;
}

