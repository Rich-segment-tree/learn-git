#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 5e4 + 5, SQRTN = 1.42e4 + 5;
int n, m, p, c;
int a[MAXN];
int B = SQRTN - 5;
int phi[50], limit;
// 带溢出标志的快速幂
struct sign { int res; bool over; };
sign Qpow(int a, int b, int mod) {
	if (mod == 1) return {0, true};
	int res = 1;
	bool flag = false;
	while (b) {
		if (b & 1) {
			if ((ll)res * a >= mod) flag = true;
			res = (ll)res * a % mod;
		}
		b >>= 1;
		if (b) {
			if ((ll)a * a >= mod) flag = true;
			a = (ll)a * a % mod;
		}
	}
	return {res, flag};
}
int Phi(int x) {
	int res = x;
	for (int i = 2; i * i <= x; ++i) {
		if (x % i) continue;
		while (x % i == 0) x /= i;
		res = res / i * (i - 1);
	}
	if (x > 1) res = res / x * (x - 1);
	return res;
}
int c1[50][SQRTN]; // c^0 c^1 …… c^{B - 1}  和 是否 >= phi[i]
bool over1[50][SQRTN];
int c2[50][SQRTN]; // c^B c^{2B} …… C^{B * B}
bool over2[50][SQRTN];
// 光速幂
void PreDo() {
	phi[0] = p;
	for (int i = 1; i < 30; ++i) {
		phi[i] = Phi(phi[i - 1]);
		if (phi[i] == 1) {
			limit = i;
			break;
		}
	}
	phi[++limit] = 1;
	// k = k % B + k / B * B;
	// c^k = c^{k % B} * c ^ {k / B * B}
	for (int i = 0; i <= limit; ++i) {
		c1[i][0] = 1;
		over1[i][0] = (1 >= phi[i]);
		for (int j = 1; j < B; ++j) {
			c1[i][j] = (ll)c1[i][j - 1] * c % phi[i];
			over1[i][j] = over1[i][j - 1] || ((ll)c1[i][j - 1] * c >= phi[i]);
		}
		c2[i][0] = 1;
		over2[i][0] = (1 >= phi[i]);
		auto pr = Qpow(c, B, phi[i]);
		for (int j = 1; j <= B; ++j) {
			c2[i][j] = (ll)c2[i][j - 1] * pr.res % phi[i];
			over2[i][j] = over2[i][j - 1] || pr.over || 
						((ll)c2[i][j - 1] * pr.res >= phi[i]);
		}
	}
}
sign Qpowc(int k, int id) {
	int a = k % B, b = k / B;
	int res = (ll)c1[id][a] * c2[id][b] % phi[id];
	bool over = over1[id][a] || over2[id][b] ||
		((ll)c1[id][a] * c2[id][b] >= phi[id]);
	return {res, over};
}
sign Calc(int id, int limcen, int nowcen) {	
	if (nowcen == limcen)
		return {a[id] % phi[nowcen], a[id] >= phi[nowcen]};
	auto idx = Calc(id, limcen, nowcen + 1);
	int val = idx.res; bool f = idx.over;
	if (f) {
		val = val % phi[nowcen + 1] + phi[nowcen + 1];
	}
	return Qpowc(val, nowcen);
}
struct Sgt {
	#define mid ((l + r) >> 1)
	#define ls (p << 1)
	#define rs (p << 1 | 1)
	#define lson ls, l, mid
	#define rson rs, mid + 1, r
	struct Node {
		int mncnt, sum;
	} t[MAXN << 2];
	Node Merge(Node &l, Node &r) {
		Node res;
		res.mncnt = std::min(l.mncnt, r.mncnt);
		res.sum = (l.sum + r.sum) % p;
		return res;
	}
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].sum = a[l];
			t[p].mncnt = 0;
			return;
		}
		BuildTree(lson), BuildTree(rson);
		t[p] = Merge(t[ls], t[rs]);
	}
	void Modify(int p, int l, int r, int x, int y) {
		if (r < x || y < l) return;
		if (t[p].mncnt >= limit) return;
		if (l == r) {	
			if (t[p].mncnt + 1 <= limit) {
				t[p].sum = Calc(l, t[p].mncnt + 1, 0).res;
				t[p].mncnt++;
				if (t[p].mncnt == limit)
					t[p].mncnt = limit + 1;
			}
			return;
		}
		if (x <= mid) Modify(lson, x, y);
		if (y > mid) Modify(rson, x, y);
		t[p] = Merge(t[ls], t[rs]);
	}
	int Query(int p, int l, int r, int x, int y) {
		if (r < x || y < l) return 0;
		if (x <= l && r <= y) return t[p].sum;
		if (x > mid) return Query(rson, x, y);
		if (y <= mid) return Query(lson, x, y);
		return (Query(lson, x, y) + Query(rson, x, y)) % ::p;
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> p >> c;
	PreDo();
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	T.BuildTree(1, 1, n);
	while (m--) {
		int op, l, r; cin >> op >> l >> r;
		if (op == 0) T.Modify(1, 1, n, l, r);
		else cout << T.Query(1, 1, n, l, r) % p << '\n';
	}
	return 0;
}
