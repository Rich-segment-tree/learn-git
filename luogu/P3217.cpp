//Êý¾ØÐÎ (mar)
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define int ll
#define double ldb
const int N = 1510;
int n;
struct node {
	int x, y;
} p[N];
struct line {
	node s, e, mid;
	int len;
	bool operator < (const line &b) const {
		if (len ^ b.len) return len < b.len;
		if (mid.x ^ b.mid.x) return mid.x < b.mid.x;
		return mid.y < b.mid.y;
	}
} l[N * N >> 1];
int num;
int dis(node a, node b) {
	return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}
int ans;
namespace IO {
#ifndef LOCAL
constexpr int Z = 1 << 22;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Z, stdin), p1 == p2) ? EOF : *p1++)
#define flush() (fwrite(obuf, p3 - obuf, 1, stdout))
#define pc(x) ((p3 - obuf < Z) ? (*p3++ = x) : (flush(), p3 = obuf , *p3++ = x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
template<typename t1>t1 read(t1 &x) {x = 0; bool f = false; char c = gc(); while (!isdigit(c)) f ^= (c == '-'), c = gc(); while (isdigit(c)) x = x * 10 + c - '0', c = gc(); return f ? x = -x : x;}
template<typename t1>void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short stk[65], top = 0; do stk[++top] = x % 10, x /= 10; while (x > 0); while (top) pc(stk[top--] + '0');}
template<typename t1, typename ...t2>void read(t1 &x, t2 &...y) {read(x), read(y...);}
template<typename t1, typename ...t2>void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' ');}
} using namespace IO;
signed main() {
	//	freopen("num.in", "r", stdin);
	//	freopen("num.out", "w", stdout);
	read(n);
	for (int i = 1; i <= n; ++i)
		read(p[i].x, p[i].y);
	for (int i = 1; i <= n; ++i) {
		for (int j = i + 1; j <= n; ++j) {
			l[++num].s = p[i];
			l[num].e = p[j];
			l[num].mid = {p[i].x + p[j].x, p[i].y + p[j].y};
			l[num].len = dis(p[i], p[j]);
		}
	}
	sort(l + 1, l + num + 1);
	for (int i = 1; i <= num; ++i) {
		for (int j = i + 1; l[j].len == l[i].len; ++j) {
			if (l[j].mid.x ^ l[i].mid.x) break;
			if (l[j].mid.y ^ l[i].mid.y) break;
			double t1 = dis(l[i].s, l[j].s);
			double t2 = dis(l[i].s, l[j].e);
			ans = max(ans, (ll)(sqrt(t1 * t2)));
		}
	}
	write(ans);
	return 0;
}
