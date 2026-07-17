//���䷽��
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const ll MAXN = 1e5 + 10, mod = 1e9 + 7;
int n, m;
ll b[MAXN];
template<typename Tp, const int N>
class SegmentTree {
  public:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		Tp sum, fang;
		Node(): sum(0), fang(0) {}
		Node operator + (const Node &b) const {
			Node res;
			res.sum = (sum + b.sum) % mod;
			res.fang = (fang + b.fang) % mod;
			return res;
		}
	} t[N << 2];
	void BuildTree(int p, int l, int r, Tp *a) {
		if (l == r) {
			t[p].sum = a[l] % mod;
			t[p].fang = a[l] * a[l] % mod;
			return;
		}
		BuildTree(lson, a);
		BuildTree(rson, a);
		t[p] = t[ls] + t[rs];
	}
	void Modify(int p, int l, int r, int x, Tp v) {
		if (l == r) {
			t[p].sum = v % mod;
			t[p].fang = v * v % mod;
			return;
		}
		if (x <= mid) Modify(lson, x, v);
		else Modify(rson, x, v);
		t[p] = t[ls] + t[rs];
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Query(lson, x, y) + Query(rson, x, y);
	}
};
SegmentTree<ll, MAXN> T;
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % mod, b >>= 1)
		if (b & 1) res = res * a % mod;
	return res;
}
ll Inv(ll x) {
	return Qpow(x, mod - 2);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, n) cin >> b[i];
	T.BuildTree(1, 1, n, b);
	while (m--) {
		ll c, x, y;
		cin >> c >> x >> y;
		if (c == 1) T.Modify(1, 1, n, x, y);
		if (c == 2) {
			auto tmp = T.Query(1, 1, n, x, y);
			ll sum = tmp.sum, fang = tmp.fang, len = y - x + 1;
			ll a = sum * Inv(len) % mod;
			ll res = fang - len * a % mod * a % mod;
			while (res < 0) res += mod;
			ll ans = res % mod * Inv(len) % mod;
			cout << ans << '\n';
		}
	}
	return 0;
}