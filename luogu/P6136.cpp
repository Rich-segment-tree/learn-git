//【模板】普通平衡树（数据加强版）
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define tplTp template<typename Tp>
#define il inline
#define cil constexpr inline
// #define int ll
// #define double ldb
const int MAXN = 2e5 + 10, MAXM = 1e6 + 10;
int n, m;
std::mt19937 engine;
int Rand() {
	return engine();
}
template<typename Tp, const int N>
class FhqTreap {
  private:
	struct Node {
		int lson, rson;
		Tp val;
		int key, size;
		Node(): lson(0), rson(0), val(0), key(0), size(0) {}
	} t[N];
	int cnt, root;
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define val(p) (t[p].val)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
  public:
	FhqTreap() { BuildTreap(); }
	void Insert(Tp val) {
		int x, y;
		Split(root, val, x, y);
		root = Merge(Merge(x, NewNode(val)), y);
	}
	void Delete(Tp val) {
		int x, y, z;
		Split(root, val, x, z);
		Split(x, val - 1, x, y);
		y = Merge(ls(y), rs(y));
		root = Merge(Merge(x, y), z);
	}
	int Rank(Tp val) {
		int x, y;
		Split(root, val - 1, x, y);
		int res = size(x) + 1;
		root = Merge(x, y);
		return res;
	}
	Tp Kth(int k) { return Kth(root, k); }
	Tp Kth(int p, int k) {
		int tmp = size(ls(p)) + 1;
		if (tmp == k) return val(p);
		if (tmp > k) return Kth(ls(p), k);
		return Kth(rs(p), k - tmp);
	}
	Tp Prev(Tp val) {
		int x, y;
		Split(root, val - 1, x, y);
		Tp res = Kth(x, size(x));
		root = Merge(x, y);
		return res;
	}
	Tp Next(Tp val) {
		int x, y;
		Split(root, val, x, y);
		Tp res = Kth(y, 1);
		root = Merge(x, y);
		return res;
	}
  private:
	int NewNode(Tp val) {
		int x = ++cnt;
		ls(x) = rs(x) = 0;
		t[x].size = 1;
		t[x].val = val;
		t[x].key = Rand();
		return x;
	}
	void BuildTreap() {
		NewNode(INT_MAX);
		NewNode(INT_MIN);
		root = 1, rs(root) = 2;
		PushUp(root);
	}
	void PushUp(int p) {
		if (p == 0) return;
		size(p) = size(ls(p)) + size(rs(p)) + 1;
	}
	void Split(int p, Tp k, int &x, int &y) {
		if (p == 0) {
			x = y = 0;
			return;
		}
		if (val(p) <= k) {
			x = p;
			Split(rs(p), k, rs(p), y);
		}
		else {
			y = p;
			Split(ls(p), k, x, ls(p));
		}
		PushUp(p);
	}
	int Merge(int x, int y) {
		if (x == 0 || y == 0) return x | y;
		if (key(x) > key(y)) {
			rs(x) = Merge(rs(x), y);
			PushUp(x);
			return x;
		}
		else {
			ls(y) = Merge(x, ls(y));
			PushUp(y);
			return y;
		}
	}
#undef ls
#undef rs
#undef val
#undef key
#undef size
};
FhqTreap < int, MAXN + MAXM > T;
int main() {
	srand(time(0));
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, n) {
		int x;
		cin >> x;
		T.Insert(x);
	}
	int preans = 0, ans = 0;
	while (m--) {
		int opt, x;
		cin >> opt >> x;
		x ^= preans;
		if (opt == 1) T.Insert(x);
		if (opt == 2) T.Delete(x);
		if (opt == 3) preans = T.Rank(x);
		if (opt == 4) preans = T.Kth(x);
		if (opt == 5) preans = T.Prev(x);
		if (opt == 6) preans = T.Next(x);
		if (opt > 2) ans ^= preans;
	}
	cout << ans;
	//	cout << '\n' << Rand() << '\n' << Rand();
	return 0;
}
