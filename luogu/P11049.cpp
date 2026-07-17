// [IOI 2024] 尼罗河船运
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
#define eb emplace_back
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define int ll
// #define double ldb
const ll INF = 0x3f3f3f3f3f3f3f3f;
const int N = 4;
class Matrix { // 矩阵
  public:
	ll a[N][N];
	ll n, m; // 行数, 列数
	Matrix() { Clear(); }
	void Clear() { Mem(a, 0x3f); n = m = 3; }
	Matrix &operator = (const ll(&b)[N][N]) {
		Clear();
		rep(i, 0, n) rep(j, 0, m)
		a[i][j] = b[i][j];
		return *this;
	}
	Matrix operator * (const Matrix &B) const { // 广义矩阵
		Matrix res;
		res.n = n, res.m = B.m;
		rep(i, 1, n) rep(j, 1, B.m)
		rep(k, 1, m)
		res.a[i][j] = std::min(res.a[i][j], a[i][k] + B.a[k][j]);
		return res;
	}
	friend std::istream &operator >> (std::istream &is, Matrix &A) {
		rep(i, 1, A.n) rep(j, 1, A.m)
		is >> A.a[i][j];
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Matrix &A) {
		rep(i, 1, A.n) {
			rep(j, 1, A.m)
			os << A.a[i][j] << ' ';
			os << '\n';
		}
		return os;
	}
};
template<typename Tp>
using vec = std::vector<Tp>;
const int MAXN = 1e5 + 10;
int n, q;
struct Object {
	int w;
	int a;
	int b;
} o[MAXN];
struct Question {
	int id, d;
	ll ans;
};
vec<Question> e;
struct Cha {
	int id, dv;
};
vec<Cha> v1, v2;
class SegmentTree {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
  public:
	Matrix t[MAXN << 2];
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].n = t[p].m = 3;
			ll tmp1[4][4] = {
				{INF, INF, INF, INF},
				{INF, o[l].a, INF, INF},
				{INF, 0, INF, INF},
				{INF, INF, 0, INF},
			};
			t[p] = tmp1;
			return;
		}
		BuildTree(lson);
		BuildTree(rson);
		t[p] = t[rs] * t[ls];
	}
	void Modify(int p, int l, int r, int x, int flag) {
		if (l == r) {
			if (flag == 1) t[p].a[1][2] = o[l].b + o[l - 1].b;
			if (flag == 2) t[p].a[1][3] = o[l].b + o[l - 1].a + o[l - 2].b;
			return;
		}
		if (x <= mid) Modify(lson, x, flag);
		else Modify(rson, x, flag);
		t[p] = t[rs] * t[ls];
	}
};
SegmentTree T;
#undef int
vec<ll> calculate_costs(vec<int> W, vec<int> A, vec<int> B, vec<int> E) {
	n = W.size(), q = E.size();
	rep(i, 1, n) o[i] = Object{W[i - 1], A[i - 1], B[i - 1]};
	std::sort(o + 1, o + n + 1, [](Object a, Object b) { return a.w < b.w; });
	rep(i, 1, q) e.eb(Question{i, E[i - 1], INF});
	std::sort(e.begin(), e.end(), [](Question a, Question b) { return a.d < b.d; });
	rep(i, 2, n) v1.eb(Cha{i, o[i].w - o[i - 1].w});
	std::sort(v1.begin(), v1.end(), [](Cha a, Cha b) { return a.dv < b.dv; });
	rep(i, 3, n) v2.eb(Cha{i, o[i].w - o[i - 2].w});
	std::sort(v2.begin(), v2.end(), [](Cha a, Cha b) { return a.dv < b.dv; });
	T.BuildTree(1, 1, n);
	int j = 0, k = 0;
	rep(i, 0, q - 1) {
		while (j < n - 1 && v1[j].dv <= e[i].d) T.Modify(1, 1, n, v1[j].id, 1), ++j;
		while (k < n - 1 && v2[k].dv <= e[i].d) T.Modify(1, 1, n, v2[k].id, 2), ++k;
		e[i].ans = T.t[1].a[1][1];
	}
	std::sort(e.begin(), e.end(), [](Question a, Question b) { return a.id < b.id; });
	vec<ll> ans;
	rep(i, 0, q - 1) ans.eb(e[i].ans);
	return ans;
};
//signed main() {
//	cin.tie(nullptr)->sync_with_stdio(false);
//	vec<ll> res = calculate_costs({15, 12, 2, 10, 21}, {5, 4, 5, 6, 3}, {1, 2, 2, 3, 2}, {5, 9, 1});
//	for(auto i : res) cout << i << "\n";
//	return 0;
//}