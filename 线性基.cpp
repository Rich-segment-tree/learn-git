// 【模板】线性基
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
int n;
const int MN = 50;
ll a[MN + 5];
bool flag; // 能否表示 0
int cnt; // 多少个基
void Insert(ll x) {
	for (int i = MN; i >= 0; --i) {
		if (x & (1ll << i)) {
			if (a[i] == 0) { a[i] = x; ++cnt; return; }
			else x ^= a[i];
		}
	}
	flag = true;
}
bool Check(ll x) {
	for (int i = MN; i >= 0; --i) {
		if (x & (1ll << i)) {
			if (a[i] == 0) return false;
			x ^= a[i];
		}
	}
	return true;
}
ll QueryMin() {
	if (flag) return 0;
	for (int i = 0; i <= MN; ++i)
		if (a[i]) return a[i];
}
ll QueryMax() {
	ll res = 0;
	for (int i = MN; i >= 0; --i) res = std::max(res, res ^ a[i]);
	return res;
}
ll QueryKth(int k) {
	k -= flag; if (k == 0) return 0;
	ll res = 0;
	for (int i = 0; i <= MN; ++i) {
		for (int j = i - 1; j >= 0; --j) {
			if (a[i] & (1ll << j)) // 化为行最简
				a[i] ^= a[j];
		}
	}
	if (k >= (1ll << cnt)) return -1;
	for (int i = 0; i < cnt; ++i)
		if (k & (1ll << i))
			res ^= a[i];
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		ll s; cin >> s;
		Insert(s);
	}
	cout << QueryMax();
	return 0;
}
