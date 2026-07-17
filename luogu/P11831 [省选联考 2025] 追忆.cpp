// [省选联考 2025] 追忆
#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
const int MAXN = 1e5 + 10, MAXQ = MAXN, MAXM = 2e5 + 10;
int n, m, q;
int a[MAXN], b[MAXN];
int mapa[MAXN], mapb[MAXN];
int blo, cntblo;
int L(int num) { return (num - 1) * blo + 1; }
int R(int num) { return std::min(n, num * blo); }
int belong(int val) { return (val - 1) / blo + 1; }
template<const size_t N>
class Bitset {
	using value_type = unsigned long long;
	bool Val(size_t pos) const { return (v[pos >> 6] >> (pos & 63)) & 1; }
public:
	static constexpr size_t len = (N + 63) >> 6;
	value_type v[len];
	Bitset() { Reset(); }
	void Reset() { memset(v, 0, sizeof(v)); }
	void Set(size_t pos) { v[pos >> 6] |= 1ull << (pos & 63); }
	void Flip(size_t pos) { v[pos >> 6] ^= 1ull << (pos & 63); }
	bool operator [] (size_t pos) const { return Val(pos); }
	
	void operator |= (const Bitset &oth) { for (size_t i = 0; i < len; ++i) v[i] |= oth.v[i]; }
	void operator &= (const Bitset &oth) { for (size_t i = 0; i < len; ++i) v[i] &= oth.v[i]; }
	void operator ^= (const Bitset &oth) { for (size_t i = 0; i < len; ++i) v[i] ^= oth.v[i]; }
	bool None() const { for (size_t i = 0; i < len; ++i) if (v[i] != 0) return false; return true; }
};
Bitset<MAXN> G[MAXN]; // 能到达的点的点集
Bitset<MAXN> A[130], B[130]; // a, b 值域分块
// A[i] 表示 >= L(i) 的点集
std::vector<int> g[MAXN];
void Solve() {
	cin >> n >> m >> q;
	blo = 1570; cntblo = 1;
	while (L(cntblo) <= n) ++cntblo;
	for (int i = 1; i <= n; ++i) g[i].clear();
	for (int i = 1; i <= m; ++i) {
		int u, v; cin >> u >> v;
		g[u].emplace_back(v);
	}
	for (int i = n; i >= 1; --i) {
		G[i].Reset();
		G[i].Set(i);
		for (auto &v : g[i]) G[i] |= G[v];
	}
	for (int i = 1; i <= cntblo; ++i) A[i].Reset(), B[i].Reset();
	for (int i = 1; i <= n; ++i) {
		cin >> a[i]; mapa[a[i]] = i;
		A[belong(a[i])].Set(i);
	}
	for (int i = 1; i <= n; ++i) {
		cin >> b[i]; mapb[b[i]] = i;
		B[belong(b[i])].Set(i);
	}
	for (int i = cntblo - 1; i >= 1; --i) {
		A[i] |= A[i + 1]; B[i] |= B[i + 1];
	}
	while (q--) {
		int op; cin >> op;
		if (op == 1) {
			int x, y; cin >> x >> y;
			int blx = belong(a[x]), bly = belong(a[y]);
			if (blx > bly) std::swap(blx, bly);
			for (int i = blx + 1; i <= bly; ++i) // A[blx] 包含 x, y 无需 flip
				A[i].Flip(x), A[i].Flip(y);
			std::swap(mapa[a[x]], mapa[a[y]]);
			std::swap(a[x], a[y]);
		}
		if (op == 2) {
			int x, y; cin >> x >> y;
			int blx = belong(b[x]), bly = belong(b[y]);
			if (blx > bly) std::swap(blx, bly);
			for (int i = blx + 1; i <= bly; ++i)
				B[i].Flip(x), B[i].Flip(y);
			std::swap(mapb[b[x]], mapb[b[y]]);
			std::swap(b[x], b[y]);
		}
		if (op == 3) {
			int x, l, r; cin >> x >> l >> r;

			int bll = belong(l), blr = belong(r);
			Bitset<MAXN> res;
			if (bll == blr) {
				for (int i = l; i <= r; ++i) res.Set(mapa[i]);
			}
			else {
				res = (blr + 1 <= cntblo) ? A[blr + 1] : Bitset<MAXN>(); // r 所在块的下一个块
				rep (i, r + 1, R(blr)) res.Set(mapa[i]);
				// res 现在是 a \in [r + 1, n] 的点集
				res ^= A[bll + 1]; // 异或之后，就是 [L(bll + 1), r] 的点集
				rep (i, l, R(bll)) res.Flip(mapa[i]);
				// res 现在是 a \in [l, r] 的点集
			}
			res &= G[x]; // 找到满足条件的点集
			if (res.None()) { cout << "0\n"; continue; }
			int pos = 1;
			for (int i = 0; i < int(res.len) && pos <= cntblo; ++i) {
				while (res.v[i] & B[pos + 1].v[i]) ++pos;
			}// 寻找与 res 有交集的一块
			int ans = 0;
			per (i, R(pos), L(pos)) {
				if (res[mapb[i]]) {
					ans = i;
					break;
				}
			}
			cout << ans << '\n';
		}
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int c, t; cin >> c >> t;
	while (t--) {
		Solve();
	}
	return 0;
}

