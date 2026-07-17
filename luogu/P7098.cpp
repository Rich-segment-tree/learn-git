//[yLOI2020] 凉凉
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::min;
using ll = long long;
const int MAXN = 15, MAXM = 1e5 + 10;
const int MAXS = 1 << 14;
const ll INF = 0x3f3f3f3f3f3f3f3f;
int n, m;

// 十年 OI 一场空，不开 long long 见祖宗！

ll a[MAXN][MAXM]; // 深度为 dep 的地铁站 j 的花费
bool vis[MAXN][MAXN]; // i, j 两条地铁能否同高度
ll val[MAXN][MAXN]; // 铁路线 i 深度为 dep，经过它应该经过的站的花费
ll cost[MAXS][MAXN]; // s 状态在 dep 深度的花费
std::bitset<MAXM> pass[MAXN]; // pass[i] 表示地铁 i 经过了哪些地铁站
ll f[MAXN][MAXS]; // 处理完深度 dep, 总共选状态 s 的花费
bool can[MAXS]; // 同一层选有哪些列车经过的状态是否合法

bool Check(int s) { // 判断一种状态是否合法
	std::vector<int> line;
	for (int i = 1; i <= n; ++i)
		if (s & (1 << (i - 1))) {
			line.emplace_back(i);
			for (int j = 0; j < (int)line.size(); ++j)
				for (int k = j + 1; k < (int)line.size(); ++k)
					if (!vis[line[j]][line[k]]) // 它们不能在同一层
						return can[s] = false;
		}
	return can[s] = true;
}

void InitVis() {
	for (int i = 1; i <= n; ++i)
		for (int j = i + 1; j <= n; ++j) {
			vis[i][j] = vis[j][i] = true;
			auto x = (pass[i] & pass[j]);
			if (x.any())
				vis[i][j] = vis[j][i] = false;
		}
}

signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i)
		for (int j = 1; j <= m; ++j)
			cin >> a[i][j];
	for (int i = 1, cnt; i <= n; ++i) {
		cin >> cnt;
		for (int j = 1, x; j <= cnt; ++j) {
			cin >> x;
			pass[i][x] = 1;
			for (int dep = 1; dep <= n; ++dep)
				val[i][dep] += a[dep][x];
		}
	}
	InitVis();
	for (int s = 0; s < (1 << n); ++s) {
		if (!Check(s)) { // 不合法
			for (int dep = 1; dep <= n; ++dep)
				cost[s][dep] = INF; // 赋个 INF
			continue;
		}
		// 合法
		for (int i = 1; i <= n; ++i)
			if (s & (1 << (i - 1)))
				for (int dep = 1; dep <= n; ++dep)
					cost[s][dep] += val[i][dep];
	}
	memset(f, 0x3f, sizeof f);
	f[0][0] = 0; // 初！始！化！
	for (int dep = 1; dep <= n; ++dep) {
		for (int s = 0; s < (1 << n); ++s) {
			f[dep][s] = f[dep - 1][s]; // 直接先把本层为空集的转移过来
			for (int t = s; t; t = (t - 1) & s) { // 这里没有枚举空集
				if (!can[t]) continue; // 子集如果不合法，不可能转移过来
				f[dep][s] = min(f[dep][s], f[dep - 1][s ^ t] + cost[t][dep]); // 异或就是在取补集
			}
		}
	}
	cout << f[n][(1 << n) - 1];
	return 0;
}