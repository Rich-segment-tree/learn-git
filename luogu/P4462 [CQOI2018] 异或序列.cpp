// [CQOI2018] 异或序列
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e5 + 10, MAXM = MAXN;
int n, m, k, a[MAXN], blo;
struct Que {
	int l, r, id;
	bool operator < (const Que &oth) {
		int bl = l / blo, obl = oth.l / blo;
		if (bl != obl) return bl < obl;
		return (bl & 1) ? r < oth.r : r > oth.r;
	}
};
std::vector<Que> ask;
int cnt[1 << 20];
ll res;
ll ans[MAXM];
void Add(int i) {
	res += cnt[a[i] ^ k]; // 注意k = 0时的情况。所以统计答案再加
	++cnt[a[i]];
}
void Del(int i) {
	--cnt[a[i]]; // 注意顺序，否则多算答案
	res -= cnt[a[i] ^ k];
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> k;
	blo = std::sqrt(n);
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		a[i] ^= a[i - 1];
	}
	for (int i = 1; i <= m; ++i) {
		Que tmp;
		cin >> tmp.l >> tmp.r;
		tmp.l--;
		tmp.id = i;
		ask.push_back(tmp);
	}
	std::sort(ask.begin(), ask.end());
	int l = 1, r = 0;
	for (auto cur : ask) {
		while (l > cur.l) Add(--l);
		while (r < cur.r) Add(++r);
		while (l < cur.l) Del(l++);
		while (r > cur.r) Del(r--);
		ans[cur.id] = res;
	}
	for (int i = 1; i <= m; ++i) cout << ans[i] << '\n';
	return 0;
}
