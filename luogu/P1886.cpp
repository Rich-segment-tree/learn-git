//滑动窗口 /【模板】单调队列
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
namespace IO {
#ifndef LOCAL
const int Z = (1 << 14);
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
} using namespace IO;
const int N = 1000010;
int n, k;
int a[N];
int cnt, ans[3][N];
struct node {
	int id, val;
};
deque<node> de, de1;
signed main() {
	re(n, k);
	for (int i = 1, x; i <= n; ++i) {
		re(x);
		while (!de.empty() && x >= de.back().val)
			de.pop_back();
		while (!de1.empty() && x <= de1.back().val)
			de1.pop_back();
		node tmp;
		tmp.id = i, tmp.val = x;
		de.push_back(tmp);
		de1.push_back(tmp);
		while (i - k >= de.front().id)
			de.pop_front();
		while (i - k >= de1.front().id)
			de1.pop_front();
		if (i >= k) {
			ans[0][++cnt] = de.front().val;
			ans[1][cnt] = de1.front().val;
		}
	}
	for (int i = 1; i <= cnt; ++i)
		write(ans[1][i]), write(' ');
	write('\n');
	for (int i = 1; i <= cnt; ++i)
		write(ans[0][i]), write(' ');
	return 0;
}
