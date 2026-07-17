//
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
// #define int ll
// #define double ldb
const int N = 12;
const ll p = 10000007;
int n, m;
class Matrix { // 矩阵
  public:
	ll a[N][N];
	ll n, m; // 行数, 列数
	Matrix(int n_, int m_): n(n_), m(m_) { Clear(); }
	Matrix(int n_, int m_, const int (&b)[N][N]) : n(n_), m(m_) {
		*this = b;
	}
	void Clear() { Mem(a, 0); }
	Matrix &operator = (const int (&b)[N][N]) {
		Clear();
		rep(i, 0, n) rep(j, 0, m)
		a[i][j] = b[i][j];
		return *this;
	}
	Matrix operator + (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] + B.a[i][j];
		return res;
	}
	Matrix operator - (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] - B.a[i][j];
		return res;
	}
	Matrix operator * (const int k) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] * k;
		return res;
	}
	Matrix operator * (const Matrix &B) const {
		Matrix res(n, B.m);
		rep(i, 0, n) rep(j, 0, B.m)
		rep(k, 0, m)
		(res.a[i][j] += a[i][k] * B.a[k][j] % p) %= p;
		return res;
	}
	friend std::istream &operator >> (std::istream &is, Matrix &A) {
		rep(i, 0, A.n) rep(j, 0, A.m)
		is >> A.a[i][j];
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Matrix &A) {
		rep(i, 0, A.n) {
			rep(j, 0, A.m)
			os << A.a[i][j] << ' ';
			os << '\n';
		}
		return os;
	}
};
Matrix Qpow(const Matrix &A, ll b) {
	Matrix res(A.n, A.m);
	rep(i, 0, res.n) res.a[i][i] = 1;
	Matrix k = A;
	for (; b; k = k * k, b >>= 1)
		if (b & 1) res = res * k;
	return res;
}
int tmp1[N][N] = {
	{10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
	{1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0},
	{1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0},
	{1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0},
	{1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0},
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0},
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0},
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
};
Matrix A(11, 11, tmp1);
int tmp2[N][N];
void Solve() {
	Mem(tmp2, 0);
	rep(i, 1, n) cin >> tmp2[i][0];
	tmp2[0][0] = 233;
	tmp2[11][0] = 3;
	Matrix B(11, 1, tmp2);
	Matrix C = Qpow(A, m) * B;
	cout << C.a[n][0] << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	while (cin >> n >> m)
		Solve();
	return 0;
}