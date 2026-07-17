//最大子段和
#include <bits/stdc++.h>
using namespace std;
#define il inline
const int N = 200010;
int n, a[N];
#define mid ((l+r)>>1)
#define ls (k<<1)
#define rs (k<<1|1)
struct node {
	int sum, lmax, rmax, maxn;
	node(): sum(0), lmax(0), rmax(0), maxn(0) {}
} t[N << 2];
il void push_up(int k) {
	t[k].sum = t[ls].sum + t[rs].sum;
	t[k].lmax = max(t[ls].lmax, t[ls].sum + t[rs].lmax);
	t[k].rmax = max(t[ls].rmax + t[rs].sum, t[rs].rmax);
	t[k].maxn = max(max(t[ls].maxn, t[rs].maxn), t[ls].rmax + t[rs].lmax);
	return;
}
il void build_tree(int k, int l, int r) {
	if (l == r) {
		t[k].sum = t[k].lmax = t[k].rmax = t[k].maxn = a[l];
		return;
	}
	build_tree(ls, l, mid);
	build_tree(rs, mid + 1, r);
	push_up(k);
	return;
}
int main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0);cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; i++)
		cin >> a[i];
	build_tree(1, 1, n);
	cout << t[1].maxn;
	return 0;
}
