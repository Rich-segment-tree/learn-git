//平面最近点对
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
//ifstream is("point.in",ios::in);
//ofstream os("point.out",ios::out);
//#define cin is
//#define cout os
#define int ll
#define double ldb
#define mid ((l+r)>>1)
const int N = 200010, INF = INT_MAX;
int n;
struct node {
	double x, y;
} p[N];
double dis(node a, node b) {
	return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}
bool cmp(node a, node b) {
	return a.x == b.x ? a.y < b.y : a.x < b.x;
}
bool cmp2(int a, int b) {
	return p[a].y < p[b].y;
}
int tmp[N];
double dfs(int l, int r) {
	if (l == r) return INF;
	if (l + 1 == r) return dis(p[l], p[r]);
	double d1 = dfs(l, mid - 1);
	double d2 = dfs(mid, r);
	double minn = min(d1, d2);
	int cnt = 0;
	for (int i = l; i <= r; i++)
		if (fabs(p[mid].x - p[i].x) <= minn)
			tmp[++cnt] = i;
	sort(tmp + 1, tmp + cnt + 1, cmp2);
	for (int i = 1; i <= cnt; i++)
		for (int j = i + 1; j <= cnt && p[tmp[j]].y - p[tmp[i]].y <= minn; j++)
			minn = min(minn, dis(p[tmp[i]], p[tmp[j]]));
	return minn;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; i++)
		cin >> p[i].x >> p[i].y;
	sort(p + 1, p + n + 1, cmp);
	cout << fixed << setprecision(4) << dfs(1, n);
	return 0;
}
