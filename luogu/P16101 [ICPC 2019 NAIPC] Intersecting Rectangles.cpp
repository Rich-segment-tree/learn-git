#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 1e5 + 5;
struct line {
	int x, y1, y2;
	int sign;
};
std::vector<line> v;
std::set<int> s;
bool ans = false;
int n;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		int x1, x2, y1, y2;
		cin >> x1 >> y1 >> x2 >> y2;
		v.push_back({x1, y1, y2, 0});
		v.push_back({x2, y1, y2, 1});
	}
	std::sort(v.begin(), v.end(), [](line &a, line &b) {
		return a.x < b.x;
	});
	for (auto &cur : v) {
		if (cur.sign == 0) {
			s.insert(cur.y1);
			s.insert(cur.y2);
		}
		auto it = s.upper_bound(cur.y1);
		if (it != s.end() && *it < cur.y2) {
			ans = true;
			break;
		}
		if (cur.sign == 1) {
			s.erase(cur.y1);
			s.erase(cur.y2);
		}
	}
	cout << (ans ? 1 : 0);
	return 0;
}
