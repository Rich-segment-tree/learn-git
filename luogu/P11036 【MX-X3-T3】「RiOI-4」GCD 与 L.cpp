#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
void Solve() {
	int a;
	cin >> a;
	int k = a & (-a);
	cout << k << ' ' << k * 2 << ' ' << a + 2 * k << '\n';
}
void Clear() {
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t = 1;
	for (cin >> t; t--;) {
		Solve();
		//Clear();
	}
	return 0;
}
