//【模板】高斯消元法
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
//#define int ll
#define double ldb
namespace IO {
#ifndef LOCAL
constexpr int Z = 1 << 20;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Z, stdin), p1 == p2) ? EOF : *p1++)
#define flush() (fwrite(obuf, p3 - obuf, 1, stdout))
#define pc(x) ((p3 - obuf < Z) ? (*p3++ = x) : (flush(), p3 = obuf , *p3++ = x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
char read(char &c) {do c = gc(); while (isspace(c)); return c;}
void write(const char c) {pc(c);}
void read(char *c) {char ch; read(ch); do *(c++) = ch; while (!isspace(ch = gc())); *c = '\0';}
void write(const char *c) {while (*c) pc(*(c++));}
str read(str &s) {char ch[100]; read(ch), s = ch; return s;}
void write(const str s) {int len = s.length(); for (int i = 0; i < len; ++i) pc(s[i]);}
template<typename t1>t1 read(t1 &x) {x = 0; bool f = false; char c = gc(); while (!isdigit(c)) f ^= (c == '-'), c = gc(); while (isdigit(c)) x = x * 10 + c - '0', c = gc(); return f ? x = -x : x;}
template<typename t1>void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short stk[65], top = 0; do stk[++top] = x % 10, x /= 10; while (x > 0); while (top) pc(stk[top--] + '0');}
template<typename t1, typename ...t2>void read(t1 &x, t2 &...y) {read(x), read(y...);}
template<typename t1, typename ...t2>void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' ');}
} using namespace IO;
const int N = 110;
int n, m;
double a[N][N];
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	read(n);
	m = n + 1;
	for (int i = 1; i <= n; ++i)
		for (int j = 1; j <= m; ++j)
			read(a[i][j]);
	for (int i = 1; i <= n; ++i) {
		int max_row = i;
		for (int j = i + 1; j <= n; ++j)
			if (fabs(a[j][i]) > fabs(a[max_row][i]))
				max_row = j;
		for (int j = 1; j <= m; ++j)
			swap(a[max_row][j], a[i][j]);
		if (fabs(a[i][i]) < 1e-8) //如果为0, 直接无解
			return cout << "No Solution", 0;
		for (int j = m; j >= 1; --j) //该行第i个系数化1
			a[i][j] /= a[i][i];
		for (int j = 1; j <= n; ++j) {
			if (j == i) continue;
			double tmp = a[j][i] / a[i][i];
			for (int k = 1; k <= m; ++k)
				a[j][k] -= a[i][k] * tmp;
		}
	}
	for (int i = 1; i <= n; ++i)
		cout << fixed << setprecision(2) << a[i][m] << '\n';
	return 0;
}
