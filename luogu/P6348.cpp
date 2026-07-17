//[PA 2011] Journeys
#include <bits/stdc++.h>
#define il inline
#define tplTp template<typename Tp>
using ll = long long;
using ull = unsigned long long;
using std::cin; using std::cout;
const int MAXN = 5e5 + 5, MAXM = 1e5 + 5;
const int MAXP = MAXN * 4 + MAXM * 2;
const int MAXE = MAXN * 8 + MAXN * 2 + 4 * MAXM * 19;
namespace FastIO {
#if defined(ONLINE_JUDGE) || !defined(LOCAL)
constexpr static size_t ISZ = 1 << 22, OSZ = 1 << 22;
char ibuf[ISZ], *pin1 = ibuf, *pin2 = ibuf, obuf[OSZ], *pout = obuf;
il char GetChar() { if (pin1 == pin2) { pin2 = (pin1 = ibuf) + fread(ibuf, 1, ISZ, stdin); if (pin1 == pin2) return EOF; } return *pin1++; }
il void Flush() { if (pout != obuf) { fwrite(obuf, 1, pout - obuf, stdout); pout = obuf; } }
il void PutChar(const char ch) { if (pout == obuf + OSZ) Flush(); *pout++ = ch; }
#define gc() GetChar()
#define pc(x) PutChar(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif // ONLINE_JUDGE || !LOCAL
il bool Read(char &ch) { while (isspace(ch = gc()) && ch != EOF); return ch != EOF; }
il void Write(const char ch) { pc(ch); }
tplTp il bool Read(Tp &x) { int f = 1; char ch = gc(); for (; (ch < '0' || ch > '9') && ch != EOF; ch = gc()) if (ch == '-') f = -1; if (ch == EOF) return false; for (x = 0; '0' <= ch && ch <= '9'; ch = gc()) x = x * 10 + (ch - '0'); return x *= f, true; }
	tplTp il void Write(Tp x) { ull ux; if (std::is_signed<Tp>::value) if (x < 0) pc('-'), ux = static_cast<ull>(-static_cast<ll>(x)); else ux = x; else ux = x; static char buf[40]; short pos = 0; do buf[pos++] = ux % 10 + '0', ux /= 10; while (ux); while (pos) pc(buf[--pos]); }
#undef gc
#undef pc
struct QIO {
	bool flag = true;
	~QIO() {
		#if defined(ONLINE_JUDGE) || !defined(LOCAL)
		Flush();
		#endif
	}
	operator bool() const { return flag; }
} io;
tplTp il QIO &operator >> (QIO &io, Tp &b) { return io.flag &= Read(b), io; }
tplTp il QIO &operator << (QIO &io, Tp b) { return Write(b), io; }
#define cin FastIO::io
#define cout FastIO::io
} // namespace FastIO
int n, m, s;
struct Edge { int v, nx, w; } e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], w}, h[u] = idx++;
}
bool vis[MAXP];
int dis[MAXP];
void Dijkstra(int s) {
	memset(dis, 0x3f, sizeof dis);
	memset(vis, 0, sizeof vis);
	std::deque<int> dq;
	dis[s] = 0;
	dq.push_back(s);
	while (!dq.empty()) {
		int u = dq.front(); dq.pop_front();
		if (vis[u]) continue;
		vis[u] = 1;
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v, w = e[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (w) dq.push_back(v);
				else dq.push_front(v);
			}
		}
	}
}
#define ls (t[p].lso)
#define rs (t[p].rso)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
	int lso, rso;
} t[MAXP];
int cnt;
int out[MAXN], in[MAXN]; // 出、入树编号
int rtout, rtin;
void BuildTreeo(int p, int l, int r) {
	if (l == r) {
		out[l] = p;
		return;
	}
	if (!ls) ls = ++cnt;
	if (!rs) rs = ++cnt;
	BuildTreeo(lson), BuildTreeo(rson);
	AddEdge(ls, p, 0), AddEdge(rs, p, 0);
}
void BuildTreei(int p, int l, int r) {
	if (l == r) {
		in[l] = p;
		return;
	}
	if (!ls) ls = ++cnt;
	if (!rs) rs = ++cnt;
	AddEdge(p, ls, 0), AddEdge(p, rs, 0);
	BuildTreei(lson), BuildTreei(rson);
}
void Modify1(int p, int l, int r, int u, int x, int y, int w) {
	if (x <= l && r <= y) { AddEdge(u, p, w); return; }
	if (x <= mid) Modify1(lson, u, x, y, w);
	if (y > mid) Modify1(rson, u, x, y, w);
}
void Modify2(int p, int l, int r, int x, int y, int v, int w) {
	if (x <= l && r <= y) { AddEdge(p, v, w); return; }
	if (x <= mid) Modify2(lson, x, y, v, w);
	if (y > mid) Modify2(rson, x, y, v, w);
}
int main() {
	//	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n >> m >> s;
	BuildTreeo(rtout = ++cnt, 1, n);
	BuildTreei(rtin = ++cnt, 1, n);
	for (int i = 1; i <= n; ++i) {
		AddEdge(in[i], out[i], 0);
		AddEdge(out[i], in[i], 0);
	}
	for (int i = 1, a, b, c, d; i <= m; ++i) {
		cin >> a >> b >> c >> d;
		int tmp = ++cnt;
		Modify2(rtout, 1, n, a, b, tmp, 1);
		Modify1(rtin, 1, n, tmp, c, d, 0);
		tmp = ++cnt;
		Modify2(rtout, 1, n, c, d, tmp, 1);
		Modify1(rtin, 1, n, tmp, a, b, 0);
	}
	Dijkstra(out[s]);
	for (int i = 1; i <= n; ++i)
		cout << dis[in[i]] << '\n';
	return 0;
}
