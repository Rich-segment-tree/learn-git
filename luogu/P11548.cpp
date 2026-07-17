//[BalticOI 2009] 矩形 (Day2)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define int ll//flag1
#define double ldb
const int N = 1510;
int n;
struct point {
	int x, y;
} p[N];
struct line {
	point start, end, mid;//首，尾，中点
	int len;//长度的平方  flag2
	//第一关键字是长度，第二关键字是中点横坐标，第三关键字是中点纵坐标
	bool operator < (const line &b) const {//排序的小于号
		if (len != b.len) return len < b.len;
		if (mid.x != b.mid.x) return mid.x < b.mid.x;
		return mid.y < b.mid.y;
	}
} l[N * N >> 1];
int num;
int dis(point a, point b) {//算距离的平方  flag2
	return (a.x - b.x) * (a.x - b.x) +
	       (a.y - b.y) * (a.y - b.y);
}
double ans;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; ++i)
		cin >> p[i].x >> p[i].y;
	for (int i = 1; i <= n; ++i) { //枚举每一条连线
		for (int j = i + 1; j <= n; ++j) {
			l[++num].start = p[i];
			l[num].end = p[j];
			l[num].mid = {p[i].x + p[j].x, p[i].y + p[j].y};//flag2
			l[num].len = dis(p[i], p[j]);
		}
	}
	sort(l + 1, l + num + 1);//排序
	for (int i = 1; i <= num; ++i) {
		for (int j = i + 1; true; ++j) {
			//排过序保证单调了，直接break就好
			if (l[j].len != l[i].len) break; //长度不等不行
			if (l[j].mid.x != l[i].mid.x) break; //中点横坐标不等不行
			if (l[j].mid.y != l[i].mid.y) break; //中点纵坐标不等也不行
			double t1 = dis(l[i].start, l[j].start);//大家画图理解
			double t2 = dis(l[i].start, l[j].end);
			ans = max(ans, sqrt(t1 * t2));
		}
	}
	cout << fixed << setprecision(0) << ans;
	return 0;
}