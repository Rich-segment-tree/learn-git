//[NordicOI 2023] Island Alliances
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 100010;
int n, m, q;
struct Union_Find { //并查集
	int fa[N];
	int size[N];
	Union_Find() {
		clear();
	}
	void clear(int n_ = N - 1) {
		for (int i = 0; i <= n_; ++i)
			fa[i] = i, size[i] = 1;
	}
	int get_root(int x) {
		return x == fa[x] ? x : fa[x] = get_root(fa[x]);//找最大祖先
	}
} U;
unordered_set<int> enemy[N];
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> m >> q;
	while (m--) {
		int a, b;
		cin >> a >> b;
		enemy[a].insert(b);
		enemy[b].insert(a);
	}
	while (q--) {
		int a, b;
		cin >> a >> b;
		a = U.get_root(a);
		b = U.get_root(b);
		if (a == b) {
			cout << "APPROVE\n";
			continue;
		}
		if (U.size[a] > U.size[b])
			swap(a, b);
		if (enemy[a].find(b) != enemy[a].end()) {
			cout << "REFUSE\n";
			continue;
		}
		cout << "APPROVE\n";
		U.size[b] += U.size[a];
		for (auto i : enemy[a]) {
			enemy[b].insert(i);
			enemy[i].insert(b);
			enemy[i].erase(a);
		}
		U.fa[a] = b;
	}
	return 0;
}
