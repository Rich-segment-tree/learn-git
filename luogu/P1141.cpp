//01รินฌ
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
typedef __int128 lll;
typedef __uint128_t ulll;
#define rep(i, a, b) for(re int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(re int i = (a); i >= (b); --i)
#define il inline
#define re register
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define fir first
#define sec second
#define mem(a,b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
namespace IO {
#ifndef LOCAL
constexpr size_t SIZE = 1 << 20;
char in[SIZE], *inptr = in, out[SIZE], *outptr = out;
il char get_char() {
	if (inptr == in + SIZE) {
		size_t len = fread(in, 1, SIZE, stdin);
		inptr = in;
		if (len == 0) return EOF;
	}
	return *inptr++;
}
il void flush() {
	fwrite(out, 1, outptr - out, stdout);
	outptr = out;
}
il void put_char(const char ch) {
	if (outptr == out + SIZE)
		flush();
	*outptr++ = ch;
}
class Flush {
  public:
	il ~Flush() {
		flush();
	}
} _;
#define gc() get_char()
#define pc(x) put_char(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
il char read(char &ch) {
	for (ch = gc(); ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t' || ch == '\0'; ch = gc()) {}
	return ch;
}
il void write(const char ch) {
	pc(ch);
}
il int read(char *c) {
	char ch;
	read(ch);
	int len = 0;
	do
		*(c++) = ch, ch = gc(), ++len;
	while (ch != ' ' && ch != '\n' && ch != '\r' && ch != '\t' && ch != '\0' && ch != EOF);
	*c = '\0';
	return len;
}
template<typename T> il void write(T *c) {
	while (*c) pc(*(c++));
}
il str read(str &s) {
	s.clear();
	char ch;
	for (read(ch); ch != ' ' && ch != '\n' && ch != '\r' && ch != '\t' && ch != '\0'; ch = gc())
		s += ch;
	return s;
}
il void write(const str s) {
	for (char ch : s) pc(ch);
}
template<typename T> il T read(T &x) {
	x = 0;
	T f = 1;
	char ch = gc();
	for (; ch < '0' || '9' < ch; ch = gc())
		if (ch == '-') f = -1;
	for (; '0' <= ch && ch <= '9'; ch = gc())
		x = x * 10 + ch - '0';
	return x = x * f;
}
template<typename T> il void write(T x) {
	if (x < 0) x = -x, pc('-');
	char stk[25];
	short top = 0;
	do
		stk[++top] = x % 10 + '0', x /= 10;
	while (x);
	while (top)
		pc(stk[top--]);
}
template<typename T, typename ...Args> il void read(T &x, Args &...y) {
	read(x), read(y...);
}
template<typename T, typename ...Args> il void write(T x, Args ...y) {
	write(x), write(y...);
}
} using namespace IO;
const int N = 1010;
int n, m;
int g[N][N];
struct father {
	int x, y;
} fa[N][N];
int Size[N][N];
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
bool vis[N][N];
il void bfs(int a, int b) {
	queue<father> q;
	q.push({a, b});
	while (!q.empty()) {
		int x = q.front().x, y = q.front().y;
		q.pop();
		if (vis[x][y]) continue;
		++Size[a][b];
		fa[x][y] = {a, b};
		vis[x][y] = true;
		rep(i, 0, 3) {
			int xx = x + dx[i], yy = y + dy[i];
			if (xx < 1 || xx > n || yy < 1 || yy > n) continue;
			if ((g[x][y] ^ g[xx][yy]) != 1) continue;
			if (!vis[xx][yy]) q.push({xx, yy});
		}
	}
}
int main() {
	read(n, m);
	rep(i, 1, n) rep(j, 1, n) {
		char ch;
		read(ch);
		g[i][j] = ch - '0';
	}
	while (m--) {
		int a, b;
		read(a, b);
		if (fa[a][b].x == 0 && fa[a][b].y == 0)
			bfs(a, b);
		write(Size[fa[a][b].x][fa[a][b].y], "\n");
	}
	return 0;
}
