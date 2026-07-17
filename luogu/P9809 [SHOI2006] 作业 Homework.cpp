#include <bits/stdc++.h>
using std::cin; using std::cout;

const int MAXN = 1e5 + 5, MAXV = 3e5 + 5, inf = 0x3f3f3f3f;
const int B = 550; // 略大于 \sqrt{V}
int n, ans[B + 5];
std::set<int> s;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= B; ++i) ans[i] = inf;
	while (n--) {
		char ch; cin >> ch;
		if (ch == 'A') {
			int x; cin >> x;
			s.insert(x);
			for (int i = 1; i <= B; ++i)
				if (ans[i] > x % i) ans[i] = x % i;
		}
		else {
			int y; cin >> y;
			if (y <= B) cout << ans[y] << '\n';
			else {
				// x = ay + r;
				int r = inf;
				for (int a = 0; a * y <= MAXV; ++a) {
					auto it = s.lower_bound(a * y);
					if (it == s.end()) break;
					r = std::min(r, *it - a * y);
				}
				cout << r << '\n';
			}
		}
	}
	return 0;
}
