// [THUSC 2017] 大魔法师
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
#define rep(i, a, b) for (int i = (a); i <= b; ++i)
#define Mem(a, b) memset(a, b, sizeof a)
const int p = 998244353;
void ModAdd(ll &x, ll y) { if ((x += y) >= p) x -= p; }
const int MAXN = 2.5e5 + 10;
int n, m;
class Matrix {
  public:
	int n, m;
	ll a[4][4];
	void Clear() { Mem(a, 0); }
	Matrix(): n(0), m(0) { Clear(); }
	Matrix(int n_, int m_): n(n_), m(m_) { Clear(); }
	Matrix(std::initializer_list<std::initializer_list<ll> > init) {
		Clear();
		n = init.size(); m = init.begin()->size();
		int i = 0, j;
		for (const auto& row : init) {
			assert((int)row.size() == m);
			j = 0;
			for (ll val : row) a[i][j++] = val;
			++i;
		}
	}
	Matrix &operator = (std::initializer_list<std::initializer_list<ll> > init) {
		*this = Matrix(init);
		return *this;
	}
	ll* operator[](int x) {
		assert(0 <= x && x < n);
		return a[x];
	}
	const ll* operator[](int x) const {
		assert(0 <= x && x < n);
		return a[x];
	}
	Matrix operator + (const Matrix& B) const {
		assert(n == B.n && m == B.m);
		Matrix res(n, m);
		rep(i, 0, n - 1) rep(j, 0, m - 1) {
			res.a[i][j] = a[i][j] + B.a[i][j];
			if (res.a[i][j] >= p) res.a[i][j] -= p;
		}
		return res;
	}
	Matrix operator * (ll k) const {
		Matrix res(n, m);
		rep(i, 0, n - 1) rep(j, 0, m - 1) res.a[i][j] = a[i][j] * k % p;
		return res;
	}
	Matrix operator * (const Matrix& B) const {
		assert(m == B.n);
		Matrix res(n, B.m);
		rep(i, 0, n - 1) rep(j, 0, B.m - 1) rep(k, 0, m - 1)
		ModAdd(res.a[i][j], a[i][k] * B.a[k][j] % p);
		return res;
	}
	bool operator == (const Matrix& B) const {
		if (n != B.n || m != B.m) return false;
		rep(i, 0, n - 1) rep(j, 0, m - 1) if (a[i][j] != B.a[i][j]) return false;
		return true;
	}
	bool operator != (const Matrix& B) const {
		return !(*this == B);
	}
	friend std::istream &operator >> (std::istream &is, Matrix &A) {
		rep(i, 0, A.n - 1) rep(j, 0, A.m - 1) is >> A.a[i][j];
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Matrix &A) {
		rep(i, 0, A.n - 1) {
			rep(j, 0, A.m - 1) os << A.a[i][j] << ' ';
			os << '\n';
		}
		return os;
	}
	Matrix Transpose() const {
		Matrix res(m, n);
		rep(i, 0, n - 1) rep(j, 0, m - 1) res.a[j][i] = a[i][j];
		return res;
	}
};
Matrix E(int n) {
	Matrix res(n, n);
	rep(i, 0, n - 1) res.a[i][i] = 1;
	return res;
}
Matrix Qpow(const Matrix& A, ll b) {
	assert(A.n == A.m);
	Matrix res = E(A.n);
	Matrix k = A;
	for (; b; k = k * k, b >>= 1)
		if (b & 1) res = res * k;
	return res;
}
Matrix a[MAXN], E4 = E(4);
class Seg {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		Matrix mat, mul;
		Node operator + (const Node &oth) const {
			Node res;
			res.mat = mat + oth.mat;
			res.mul = E4;
			return res;
		}
	} t[MAXN << 2];
  public:
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].mat = a[l];
			t[p].mul = E4;
			return;
		}
		BuildTree(lson), BuildTree(rson);
		t[p] = t[ls] + t[rs];
	}
	void Mul(int p, Matrix &A) {
		t[p].mat = t[p].mat * A;
		t[p].mul = t[p].mul * A;
	}
	void PushDown(int p) {
		if (t[p].mul != E4) {
			Mul(ls, t[p].mul);
			Mul(rs, t[p].mul);
			t[p].mul = E4;
		}
	}
	void Modify(int p, int l, int r, int x, int y, Matrix &A) {
		if (x <= l && r <= y) {
			Mul(p, A);
			return;
		}
		PushDown(p);
		if (x <= mid) Modify(lson, x, y, A);
		if (y > mid) Modify(rson, x, y, A);
		t[p] = t[ls] + t[rs];
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		PushDown(p);
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Query(lson, x, y) + Query(rson, x, y);
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		int ai, bi, ci;
		cin >> ai >> bi >> ci;
		a[i] = {{ai, bi, ci, 1}};
	}
	T.BuildTree(1, 1, n);
	cin >> m;
	while (m--) {
		int op, l, r, v;
		cin >> op >> l >> r;
		if (op == 1) {
			Matrix A = {{1, 0, 0, 0},
				{1, 1, 0, 0},
				{0, 0, 1, 0},
				{0, 0, 0, 1}
			};
			T.Modify(1, 1, n, l, r, A);
		}
		if (op == 2) {
			Matrix A = {{1, 0, 0, 0},
				{0, 1, 0, 0},
				{0, 1, 1, 0},
				{0, 0, 0, 1}
			};
			T.Modify(1, 1, n, l, r, A);
		}
		if (op == 3) {
			Matrix A = {{1, 0, 1, 0},
				{0, 1, 0, 0},
				{0, 0, 1, 0},
				{0, 0, 0, 1}
			};
			T.Modify(1, 1, n, l, r, A);
		}
		if (op == 4) {
			cin >> v;
			Matrix A = {{1, 0, 0, 0},
				{0, 1, 0, 0},
				{0, 0, 1, 0},
				{v, 0, 0, 1}
			};
			T.Modify(1, 1, n, l, r, A);
		}
		if (op == 5) {
			cin >> v;
			Matrix A = {{1, 0, 0, 0},
				{0, v, 0, 0},
				{0, 0, 1, 0},
				{0, 0, 0, 1}
			};
			T.Modify(1, 1, n, l, r, A);
		}
		if (op == 6) {
			cin >> v;
			Matrix A = {{1, 0, 0, 0},
				{0, 1, 0, 0},
				{0, 0, 0, 0},
				{0, 0, v, 1}
			};
			T.Modify(1, 1, n, l, r, A);
		}
		if (op == 7) {
			auto A = T.Query(1, 1, n, l, r).mat;
			cout << A[0][0] << ' ' << A[0][1] << ' ' << A[0][2] << '\n';
		}
	}
	return 0;
}
