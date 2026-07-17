//[TJOI2017] 可乐（数据加强版）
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
const ll p = 2017;
template<const int N, const int M>
class Matrix { // 矩阵
  public:
	ll a[N][M];
	ll n, m; // 行数, 列数
	Matrix(int n_, int m_) { n = n_, m = m_; Clear(); }
	void Clear() { Mem(a, 0); }
	Matrix operator + (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 1, n) rep(j, 1, m)
		res.a[i][j] = a[i][j] + B.a[i][j];
		return res;
	}
	Matrix operator - (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 1, n) rep(j, 1, m)
		res.a[i][j] = a[i][j] - B.a[i][j];
		return res;
	}
	Matrix operator * (const int k) const {
		Matrix res(n, m);
		rep(i, 1, n) rep(j, 1, m)
		res.a[i][j] = a[i][j] * k;
		return res;
	}
	Matrix operator * (const Matrix &B) const {
		Matrix res(n, B.m);
		rep(i, 1, n) rep(j, 1, B.m)
		rep(k, 1, m)
		(res.a[i][j] += a[i][k] * B.a[k][j] % p) %= p;
		return res;
	}
	friend std::istream &operator >> (std::istream &in, Matrix &A) {
		rep(i, 1, A.n) rep(j, 1, A.m)
		in >> A.a[i][j];
		return in;
	}
	friend std::ostream &operator << (std::ostream &out, Matrix &A) {
		rep(i, 1, A.n) {
			rep(j, 1, A.m)
			out << A.a[i][j] << ' ';
			out << '\n';
		}
		return out;
	}
};
template<const int N, const int M>
Matrix<N, M> Qpow(const Matrix<N, M> &A, ll b) { // 矩阵快速幂
	Matrix<N, M> res = A, k = A;
	b--;
	for (; b; k = k * k, b >>= 1)
		if (b & 1) res = res * k;
	return res;
}
int n, m, t;
ll ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	Matrix<105, 105> A(n + 1, n + 1);
	rep(i, 1, n + 1) A.a[i][n + 1] = A.a[i][i] = 1;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		A.a[u][v] = 1;
		A.a[v][u] = 1;
	}
	cin >> t;
	A = Qpow(A, t);
	rep(i, 1, n + 1)(ans += A.a[1][i]) %= p;
	cout << ans;
	return 0;
}