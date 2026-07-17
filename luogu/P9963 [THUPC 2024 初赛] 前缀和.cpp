#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
int n, l, r;
double p;
void Solve() {
	cin >> n >> p >> l >> r;
	cout << std::fixed << std::setprecision(10) << (r - l + 1) * p;
}
void Clear() {
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve();
		//Clear();
	}
	return 0;
}
