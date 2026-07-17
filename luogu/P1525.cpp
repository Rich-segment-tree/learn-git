//[NOIP2010 提高组] 关押罪犯
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 20010, M = 1e5 + 10;
int n, m;
struct criminal {
	int a, b, c;
	il bool operator < (const criminal &x) const {
		return c > x.c;
	}
} p[M];
int enemy[N];
template<const int N>
class union_find {
  private:
	int fa[N], size[N];
  public:
	union_find() {
		clear();
	}
	il void clear(const int n_ = N - 1) {
		rep(i, 0, n_) fa[i] = i, size[i] = 1;
	}
	il int find(const int x) {
		return x == fa[x] ? x : fa[x] = find(fa[x]);
	}
	il bool merge(int x, int y) {
		x = find(x), y = find(y);
		if (x == y) return false;
		if (size[x] < size[y]) swap(x, y);
		fa[y] = x;
		size[x] += size[y];
		size[y] = 0;
		return true;
	}
	il bool query(const int x, const int y) {
		return find(x) == find(y);
	}
};
union_find<N> u;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	rep(i, 1, m) cin >> p[i].a >> p[i].b >> p[i].c;
	sort(p + 1, p + m + 1);
	rep(i, 1, m + 1) {
		int a = p[i].a, b = p[i].b, c = p[i].c;
		if (u.query(a, b)) {
			cout << c;
			break;
		}
		if (enemy[a] == 0) enemy[a] = b;
		else u.merge(enemy[a], b);
		if (enemy[b] == 0) enemy[b] = a;
		else u.merge(enemy[b], a);
	}
	return 0;
}
