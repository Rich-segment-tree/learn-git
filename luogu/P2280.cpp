//[HNOI2003] 激光炸弹
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define fir first
#define sec second
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
namespace IO {
#ifndef LOCAL
constexpr static size_t MAX_BUF_SIZE = 1 << 20;
static char inbuf[MAX_BUF_SIZE], *inbufptr = inbuf, outbuf[MAX_BUF_SIZE], *outbufptr = outbuf;
inline char get_char() {
	if (inbufptr == inbuf + MAX_BUF_SIZE) {
		size_t len = fread(inbuf, 1, MAX_BUF_SIZE, stdin);
		inbufptr = inbuf;
		if (len == 0) return EOF;
	}
	return *inbufptr++;
}
inline void flush() {
	fwrite(outbuf, 1, outbufptr - outbuf, stdout);
	outbufptr = outbuf;
}
inline void put_char(const char c) {
	if (outbufptr == outbuf + MAX_BUF_SIZE)
		flush();
	*outbufptr++ = c;
}
class Flush {
  public: inline ~Flush() {
		flush();
	}
} _;
#define gc() get_char()
#define pc(x) put_char(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
inline char read(char &ch) {
	do
		ch = gc();
	while (isspace(ch));
	return ch;
}
inline void write(const char ch) {
	pc(ch);
}
inline string read(string &s) {
	char ch;
	read(ch);
	while (!isspace(ch))
		s.push_back(ch), read(ch);
	return s;
}
inline void write(const string s) {
	for (char ch : s)
		pc(ch);
}
template<typename t1> inline t1 read(t1 &x) {
	x = 0;
	t1 f = 1;
	char ch = gc();
	while (ch < '0' || '9' < ch) {
		if (ch == '-') f = -1;
		ch = gc();
	}
	while ('0' <= ch && ch <= '9')
		x = x * 10 + ch - '0', ch = gc();
	return x = x * f;
}
template<typename t1> inline void write(t1 x) {
	if (x < 0) x = -x, pc('-');
	short stk[25], top = 0;
	do
		stk[++top] = x % 10, x /= 10;
	while (x > 0);
	while (top)
		pc(stk[top--] + '0');
}
template<typename t1, typename ...t2> inline void read(t1 &x, t2 &...y) {
	read(x), read(y...);
}
template<typename t1, typename ...t2> inline void write(t1 x, t2 ...y) {
	write(x), pc(' '), write(y...), pc(' ');
}
} using namespace IO;
const int N = 5010;
int n, m, a[N][N];
int s[N][N];//二维前缀和
int ans;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	read(n, m);
	rep(i, 1, n) {
		int x, y, v;
		read(x, y, v);
		a[x + 1][y + 1] += v;
	}
	rep(i, 1, 5001)
	rep(j, 1, 5001) {
		s[i][j] += s[i][j - 1] + a[i][j];
	}
	rep(i, 1, 5001)
	rep(j, 1, 5001) {
		s[i][j] += s[i - 1][j];
	}
	rep(i, m, 5001)
	rep(j, m, 5001) {
		ans = max(ans, s[i][j] - s[i - m][j] - s[i][j - m] + s[i - m][j - m]);
	}
	write(ans);
	return 0;
}
