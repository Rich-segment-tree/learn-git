//[NOIP1999 提高组] 导弹拦截
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define pre(i,x,y) for(int i=(x);i>=(y);i--)
#define debug(x) cerr<<#x<<'='<<x<<' '
#define sc scanf
#define pr printf

//ifstream is(".in",ios::in);
//ofstream os(".out",ios::out);
//#define cin is
//#define cout os
const int N = 50010, M = 100010;
int n, a[M], dp[M];
struct node {
	int max_dp;
	node(): max_dp(0) {}
} t[N << 2];
#define mid ((l+r)>>1)
#define ls (k<<1)
#define rs (k<<1|1)
il void build_tree(int k, int l, int r) {
	if (l == r) {
		t[k].max_dp = 0;
		return;
	}
	build_tree(ls, l, mid);
	build_tree(rs, mid + 1, r);
	t[k].max_dp = max(t[ls].max_dp, t[rs].max_dp);
	return;
}
il void modify(int k, int l, int r, int x, int v) {
	if (l == r) {
		t[k].max_dp = max(t[k].max_dp, v);
		return;
	}
	if (x <= mid) modify(ls, l, mid, x, v);
	else modify(rs, mid + 1, r, x, v);
	t[k].max_dp = max(t[ls].max_dp, t[rs].max_dp);
	return;
}
il int query(int k, int l, int r, int x, int y) {
	if (x <= l && r <= y) return t[k].max_dp;
	int res = 0;
	if (x <= mid) res = max(res, query(ls, l, mid, x, y));
	if (y > mid) res = max(res, query(rs, mid + 1, r, x, y));
	return res;
}
int s_cnt, s_min[N];
int main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0);cout.tie(0);
	while (cin >> a[++n]);
	n--;
	build_tree(1, 1, 50000);
	for (int i = 1; i <= n; i++) {
		dp[i] = query(1, 1, 50000, a[i], 50000) + 1;
		modify(1, 1, 50000, a[i], dp[i]);
	}
	cout << query(1, 1, 50000, 1, 50000) << '\n';
	for (int i = 1; i <= n; i++) {
		bool f = 0;
		int sys = 0, s_min_min = INT_MAX;
		for (int j = 1; j <= s_cnt; j++) {
			if (s_min[j] >= a[i]) {
				if (s_min[j] < s_min_min) {
					s_min_min = s_min[j];
					sys = j;
					f = 1;
				}
				f = 1;
			}
		}
		if (!f) {
			s_cnt++;
			s_min[s_cnt] = a[i];
		}
		else
			s_min[sys] = a[i];
	}
	cout << s_cnt;
	return 0;
}
