#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 8e5 + 5;
const ll MOD = 998244353;
int n, m;
struct Node {
	int a, b, c, d, id;
	ll cnt, val;
	bool tag;
	bool operator == (const Node &oth) const {
		return a == oth.a && b == oth.b && c == oth.c && d == oth.d;
	}
	bool operator != (const Node &oth) const { return !(*this == oth); }
} p[MAXN], b[MAXN], c[MAXN];
struct Answer {
	ll val, cnt;
	Answer(): val(0), cnt(0) {}
	Answer(ll val_, ll cnt_): val(val_), cnt(cnt_) {}
} dp[MAXN];
std::vector<int> lsh;
int GetRank(int x) { return std::lower_bound(lsh.begin(), lsh.end(), x) - lsh.begin() + 1; }
void ModAdd(ll &x, ll y) { if ((x += y) >= MOD) x -= MOD; }
struct BIT {
	Answer t[MAXN];
	void Upd(int p, Answer v) {
		for (int i = p; i < MAXN; i += (i & (-i))) {
			if (v.val > t[i].val) t[i] = v;
			else if (v.val == t[i].val) ModAdd(t[i].cnt, v.cnt);
		}
	}
	Answer Qry(int p) {
		Answer res;
		for (int i = p; i; i -= (i & (-i))) {
			if (res.val < t[i].val) res = t[i];
			else if (res.val == t[i].val) ModAdd(res.cnt, t[i].cnt);
		}
		return res;
	}
	void Del(int p) {
		for (int i = p; i < MAXN; i += (i & (-i)))
			t[i] = Answer();
	}
} T;
void CDQ2(int L, int R) {
	if (L >= R) return;
	int mid = (L + R) >> 1;
	CDQ2(L, mid);
	rep (i, L, R) c[i] = b[i];
	auto cmp = [](Node &x, Node &y) {
		if (x.c != y.c) return x.c < y.c;
		if (x.d != y.d) return x.d < y.d;
		if (x.b != y.b) return x.b < y.b;
		return x.a < y.a;
	};
	std::sort(c + L, c + mid + 1, cmp);
	std::sort(c + mid + 1, c + R + 1, cmp);
	int i = L, j = mid + 1;
	while (j <= R) {
		if (c[j].tag) { // 原先在左边现在在右边
			++j; continue;
		}
		while (i <= mid && c[i].c <= c[j].c) {
			if (c[i].tag) // 两次都在左边才能对右边产生贡献
				T.Upd(c[i].d, dp[c[i].id]);
			++i;
		}
		auto res = T.Qry(c[j].d);
		res.val += c[j].val;
		if (res.val > dp[c[j].id].val) {
			dp[c[j].id] = res;
		}
		else if (res.val == dp[c[j].id].val) {
			ModAdd(dp[c[j].id].cnt, res.cnt);
		}
		++j;
	}
	for (int k = L; k < i; ++k)
		if (c[k].tag) T.Del(c[k].d);
	CDQ2(mid + 1, R);
}

void CDQ1(int L, int R) {
	if (L >= R) return;
	int mid = (L + R) >> 1;
	CDQ1(L, mid);
	rep (i, L, R) b[i] = p[i];
	rep (i, L, mid) b[i].tag = 1;
	std::sort(b + L, b + R + 1, [](Node &x, Node &y) {
		if (x.b != y.b) return x.b < y.b;
		if (x.c != y.c) return x.c < y.c;
		if (x.d != y.d) return x.d < y.d;
		return x.a < y.a;
	});
	CDQ2(L, R);
	CDQ1(mid + 1, R);
}

int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep (i, 1, n) {
		cin >> p[i].a >> p[i].b >> p[i].c >> p[i].d >> p[i].val;
		lsh.push_back(p[i].d);
	}
	std::sort(lsh.begin(), lsh.end());
	rep (i, 1, n) p[i].d = GetRank(p[i].d);
	std::sort(p + 1, p + n + 1, [](Node &x, Node &y) {
		if (x.a != y.a) return x.a < y.a;
		if (x.b != y.b) return x.b < y.b;
		if (x.c != y.c) return x.c < y.c;
		return x.d < y.d;
	});
	int tot = 0;
	for (int i = 1; i <= n; ++i) {
		if (p[i] != p[tot]) p[++tot] = p[i];
		else p[tot].val += p[i].val;
	}
	n = tot;
	rep (i, 1, n) {
		p[i].id = i;
		dp[i] = {p[i].val, 1};

	}
	CDQ1(1, n);
	Answer ans;
	rep (i, 1, n) {
		if (dp[i].val > ans.val) {
			ans = dp[i];
		}
		else if (dp[i].val == ans.val) {
			ModAdd(ans.cnt, dp[i].cnt);
		}
	}
	cout << ans.val << '\n' << ans.cnt;
	return 0;
}