#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 1e5 + 5;
int n, q;
struct stu { int s, t, sum; } st[MAXN];
int x[MAXN], y[MAXN], z[MAXN];
bool needRongchi[MAXN];
struct Que { int lim1, lim2, id; };
std::vector<Que> v1; // s >= a && t >= b +
std::vector<Que> v2; // t >= b && s + t < c -
std::vector<Que> v3; // s >= a && s + t < c -
std::vector<Que> v4; //  s < a && t < b -
std::vector<Que> v5; // s + t < c +
struct BIT {
	int t[MAXN * 6];
	void Clear() { memset(t, 0, sizeof t); }
	void Add(int p, int v) { for (int i = p; i < MAXN * 6; i += (i & (-i))) t[i] += v; }
	int Sum(int p) { int res = 0; for (int i = p; i; i -= (i & (-i))) res += t[i]; return res; }
	int Query(int l, int r) { return Sum(r) - Sum(l - 1); }
} T;
std::vector<int> lsh;
void GetRank(int &v) { v = std::lower_bound(lsh.begin(), lsh.end(), v) - lsh.begin() + 1; }
int ans[MAXN];
void Solve(std::vector<Que> &v, int o1, bool big1, int o2, bool big2, int sign) {
	if (v.empty()) return;
	auto Get1 = [o1](const stu &a) {
		if (o1 == 1) return a.s; if (o1 == 2) return a.t; if (o1 == 3) return a.sum;
	};
	auto Get2 = [o2](const stu &a) {
		if (o2 == 1) return a.s; if (o2 == 2) return a.t; if (o2 == 3) return a.sum;
	};
	auto cmp = [big1, big2](Que &a, Que &b) {
		if (a.lim1 != b.lim1) return big1 ? a.lim1 > b.lim1 : a.lim1 < b.lim1;
		else return big2 ? a.lim2 > b.lim2 : a.lim2 < b.lim2;
	};
	std::sort(v.begin(), v.end(), cmp);
	std::sort(st + 1, st + n + 1, [&](const stu &a, const stu &b) {
		 return big1 ? Get1(a) > Get1(b) : Get1(a) < Get1(b);
	});
	int i = 1;
	T.Clear();
	for (auto &q : v) {
		int lim1 = q.lim1, lim2 = q.lim2;
		if (big1) {
			for (; i <= n && Get1(st[i]) >= lim1; ++i)
				T.Add(Get2(st[i]), 1);
		}
		else {
			for (; i <= n && Get1(st[i]) < lim1; ++i)
				T.Add(Get2(st[i]), 1);
		}
		int cur = 0;
		if (big2) cur = T.Query(lim2, MAXN * 6 - 1);
		else cur = T.Sum(lim2 - 1);
		ans[q.id] += cur * sign;
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> q;
	lsh.reserve((n + q) * 3);
	v1.reserve(q); v2.reserve(q); v3.reserve(q); v4.reserve(q); v5.reserve(q);
	for (int i = 1; i <= n; ++i) {
		cin >> st[i].s >> st[i].t;
		st[i].sum = st[i].s + st[i].t;
		lsh.push_back(st[i].s); lsh.push_back(st[i].t); lsh.push_back(st[i].sum);
	}
	for (int i = 1; i <= q; ++i) {
		cin >> x[i] >> y[i] >> z[i];
		needRongchi[i] = (x[i] + y[i] < z[i]);
		lsh.push_back(x[i]); lsh.push_back(y[i]); lsh.push_back(z[i]);
	}
	std::sort(lsh.begin(), lsh.end());
	lsh.erase(std::unique(lsh.begin(), lsh.end()), lsh.end());
	for (int i = 1; i <= n; ++i) {
		GetRank(st[i].s); GetRank(st[i].t); GetRank(st[i].sum);
	}
	for (int i = 1; i <= q; ++i) {
		GetRank(x[i]); GetRank(y[i]); GetRank(z[i]);
		v1.push_back({x[i], y[i], i});
		if (needRongchi[i]) {
			v2.push_back({y[i], z[i], i});
			v3.push_back({x[i], z[i], i});
			v4.push_back({x[i], y[i], i});
			v5.push_back({z[i], 0, i});
		}
	}
	Solve(v1, 1/*S*/, true, 2/*T*/, true, +1);
	Solve(v2, 2/*T*/, true, 3/*SUM*/, false, -1);
	Solve(v3, 1/*S*/, true, 3/*SUM*/, false, -1);
	Solve(v4, 1/*S*/, false,2/*T*/, false, -1);
	if (!v5.empty()) {
		std::sort(v5.begin(), v5.end(), [](const Que &a, const Que &b) {
			return a.lim1 < b.lim1;
		});
		std::sort(st + 1, st + n + 1, [](const stu &a, const stu &b) {
			return a.sum < b.sum;
		});
		int i = 1;
		for (auto &q : v5) {
			while (i <= n && st[i].sum < q.lim1) ++i;
			ans[q.id] += (i - 1);
		}
	}
	for (int i = 1; i <= q; ++i) cout << ans[i] << '\n';
	return 0;
}
