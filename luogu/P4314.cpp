// CPU 监控
#include <bits/stdc++.h>
#define il inline
#define tplTp template<typename Tp>
using ll = long long;
using ull = unsigned long long;
using std::cin; using std::cout; using std::max;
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

const int MAXN = 1e5 + 10, inf = INT_MAX;
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
	int mx, mxh;
	int add, addh, cov, covh;
} t[MAXN << 2];
void PushUp(int p) {
	t[p].mx = max(t[ls].mx, t[rs].mx);
	t[p].mxh = max(t[ls].mxh, t[rs].mxh);
}
void Cov(int p, int v, int hv) {
	t[p].mx = v;
	t[p].mxh = max(t[p].mxh, hv);
	t[p].cov = v;
	t[p].covh = max(t[p].covh, hv);
}
void Add(int p, int v, int hv) {
	if (t[p].cov != inf) {
		Cov(p, t[p].cov + v, t[p].cov + hv);
		return;
	}
	t[p].mxh = max(t[p].mxh, t[p].mx + hv);
	t[p].addh = max(t[p].addh, t[p].add + hv);
	t[p].add += v;
	t[p].mx += v;
}
void PushDown(int p) {
	if (t[p].add || t[p].addh) {
		Add(ls, t[p].add, t[p].addh);
		Add(rs, t[p].add, t[p].addh);
		t[p].add = t[p].addh = 0;
	}
	if (t[p].cov != inf) {
		Cov(ls, t[p].cov, t[p].covh);
		Cov(rs, t[p].cov, t[p].covh);
		t[p].cov = inf;
	}
}
void BuildTree(int p, int l, int r, int *a) {
	t[p].add = t[p].addh = 0;
	t[p].cov = inf;
	t[p].covh = -inf;
	if (l == r) {
		t[p].mx = t[p].mxh = a[l];
		return;
	}
	BuildTree(lson, a), BuildTree(rson, a);
	PushUp(p);
}
void ModifyAdd(int p, int l, int r, int x, int y, int v) {
	if (x <= l && r <= y) {
		Add(p, v, v);
		return;
	}
	PushDown(p);
	if (x <= mid) ModifyAdd(lson, x, y, v);
	if (y > mid) ModifyAdd(rson, x, y, v);
	PushUp(p);
}
void ModifyCov(int p, int l, int r, int x, int y, int v) {
	if (x <= l && r <= y) {
		Cov(p, v, v);
		return;
	}
	PushDown(p);
	if (x <= mid) ModifyCov(lson, x, y, v);
	if (y > mid) ModifyCov(rson, x, y, v);
	PushUp(p);
}
int QueryMax(int p, int l, int r, int x, int y) {
	if (x <= l && r <= y) return t[p].mx;
	PushDown(p);
	if (y <= mid) return QueryMax(lson, x, y);
	if (x > mid) return QueryMax(rson, x, y);
	return max(QueryMax(lson, x, y), QueryMax(rson, x, y));
}
int QueryMaxh(int p, int l, int r, int x, int y) {
	if (x <= l && r <= y) return t[p].mxh;
	PushDown(p);
	if (y <= mid) return QueryMaxh(lson, x, y);
	if (x > mid) return QueryMaxh(rson, x, y);
	return max(QueryMaxh(lson, x, y), QueryMaxh(rson, x, y));
}
int n, m, a[MAXN];
int main() {
	//	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	BuildTree(1, 1, n, a);
	cin >> m;
	while (m--) {
		char op; int x, y, z;
		cin >> op >> x >> y;
		if (op == 'Q')
			cout << QueryMax(1, 1, n, x, y) << '\n';
		else if (op == 'A')
			cout << QueryMaxh(1, 1, n, x, y) << '\n';
		else if (op == 'P') {
			cin >> z;
			ModifyAdd(1, 1, n, x, y, z);
		}
		else if (op == 'C') {
			cin >> z;
			ModifyCov(1, 1, n, x, y, z);
		}
	}
	return 0;
}
