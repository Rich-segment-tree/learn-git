//TOMµÄÓÎÏ· (tom)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
#define double ldb
const int N = 250010;
int n, m;
struct node {
	double x, y;
};
struct square {
	node p[3];
} s[N];
int numsqu;
struct circle {
	node p;
	double r;
} c[N];
int numcir;
double dis(node a, node b) {
	return sqrtl((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}
bool inrange(double a, double b, double c) {
	return (a < b && b < c) || (c < b && b < a);
}
bool inrange(node a, node p, node b) {
	return inrange(a.x, p.x, b.x) && inrange(a.y, p.y, b.y);
}
signed main() {
	//	freopen("tom.in", "r", stdin);
	//	freopen("tom.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		char ch;
		cin >> ch;
		if (ch == 'r') {
			++numsqu;
			cin >> s[numsqu].p[1].x >> s[numsqu].p[1].y >> s[numsqu].p[2].x >> s[numsqu].p[2].y;
		}
		if (ch == 'c') {
			++numcir;
			cin >> c[numcir].p.x >> c[numcir].p.y >> c[numcir].r;
		}
	}
	while (m--) {
		node now;
		cin >> now.x >> now.y;
		int ans = 0;
		for (int i = 1; i <= numsqu; ++i) {
			if (inrange(s[i].p[1], now, s[i].p[2]))
				ans++;
		}
		for (int i = 1; i <= numcir; ++i) {
			if (dis(now, c[i].p) < c[i].r)
				ans++;
		}
		cout << ans << '\n';
	}
	return 0;
}
