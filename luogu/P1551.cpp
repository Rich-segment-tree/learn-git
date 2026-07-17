//亲戚
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 5010;
int n, m, p;
class Union_Find { //并查集
	int fa[N], size[N];
  public:
	Union_Find() {clear();}
	void clear(int n_ = N - 1) {
		for (int i = 0; i <= n_; ++i)
			fa[i] = i, size[i] = 1;
	}
	int find(int x) { //找最大祖先
		return x == fa[x] ? x : fa[x] = find(fa[x]);
	}
	bool merge(int x, int y) { //合并,成功返回1,失败返回0
		x = find(x), y = find(y);
		if (x == y) return 0;
		if (size[x] < size[y]) swap(x, y);
		fa[y] = x;
		size[x] += size[y];
		size[y] = 0;
		return 1;
	}
	bool query(int x, int y) { //查询是否在统一集合
		return find(x) == find(y);
	}
	int get_size(int x) { //查询所在集合的大小
		return size[find(x)];
	}
};
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	Union_Find U;
	cin >> n >> m >> p;
	while (m--) {
		int a, b;
		cin >> a >> b;
		U.merge(a, b);
	}
	while (p--) {
		int a, b;
		cin >> a >> b;
		cout << (U.query(a, b) ? "Yes\n" : "No\n");
	}
	return 0;
}
