// [SNOI2017] 一个简单的询问
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 5e4 + 10, MAXQ = MAXN;
int n, a[MAXN], blo;
int q;
struct Que {
	int r1, r2;
	int id, sign;
	bool operator < (const Que &oth) const {
		if (r1 / blo != oth.r1 / blo) return r1 < oth.r1;
		return (r1 / blo) & 1 ? r2 < oth.r2 : r2 > oth.r2;
	}
};
std::vector<Que> ask;
ll ans[MAXQ];
int cnt1[MAXN], cnt2[MAXN]; // [1, r1] [1, r2] 出现次数
ll res;
void AddL(int i) {
	int x = a[i];
	res += cnt2[x];
	++cnt1[x];
}
void AddR(int i) {
	int x = a[i];
	res += cnt1[x];
	++cnt2[x];
}
void DelL(int i) {
	int x = a[i];
	res -= cnt2[x];
	--cnt1[x];
}
void DelR(int i) {
	int x = a[i];
	res -= cnt1[x];
	--cnt2[x];
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	blo = sqrt(n);
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	cin >> q;
	for (int i = 1; i <= q; ++i) {
		int l1, r1, l2, r2;
		cin >> l1 >> r1 >> l2 >> r2;
		ask.push_back({r1, r2, i, 1});
		ask.push_back({r1, l2 - 1, i, -1});
		ask.push_back({l1 - 1, r2, i, -1});
		ask.push_back({l1 - 1, l2 - 1, i, 1});
	}
	std::sort(ask.begin(), ask.end());
	int r1 = 0, r2 = 0;
	for (auto &cur :ask) {
		while (r1 < cur.r1) AddL(++r1);
		while (r1 > cur.r1) DelL(r1--);
		while (r2 < cur.r2) AddR(++r2);
		while (r2 > cur.r2) DelR(r2--);
		ans[cur.id] += res * cur.sign;
	}
	for (int i = 1; i <= q; ++i) cout << ans[i] << '\n';
	return 0;
}
