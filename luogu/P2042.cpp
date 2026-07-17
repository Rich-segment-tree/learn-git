#include <bits/stdc++.h>
using namespace std;
const int N = 6e5, INF = 1e9;
int n, m;
int max(int a, int b, int c) { //三个数取最大
	return max(max(a, b), c);
}
struct Treap {
	queue<int> trashcan;
	struct Node {
		int lson, rson, size, val, cov, key;
		int rev_tag, cov_tag;
		int sum, lmax, rmax, maxn;
	} t[N];
	int root, cnt;
	int newnode(int k) {
		int x;
		if (!trashcan.empty())//先垃圾篓里面找
			x = trashcan.front(), trashcan.pop();
		else
			x = ++cnt;
		t[x].lson = t[x].rson = t[x].cov = t[x].rev_tag = t[x].cov_tag = 0;
		t[x].size = 1;
		t[x].val = t[x].sum = t[x].maxn = k;
		t[x].lmax = t[x].rmax = max(0, k);
		t[x].key = rand();//随机优先级
		return x;
	}
	void push_up(int p) {
		if (!p) return;
		t[p].size = t[t[p].lson].size + t[t[p].rson].size + 1;
		t[p].sum = t[t[p].lson].sum + t[t[p].rson].sum + t[p].val;
		t[p].lmax = max(t[t[p].lson].lmax, t[t[p].lson].sum + t[p].val + t[t[p].rson].lmax, 0);//与0取最大
		t[p].rmax = max(t[t[p].rson].rmax, t[t[p].rson].sum + t[p].val + t[t[p].lson].rmax, 0);
		t[p].maxn = max(t[p].val, t[p].val + t[t[p].lson].rmax + t[t[p].rson].lmax);
		if (t[p].lson) t[p].maxn = max(t[p].maxn, t[t[p].lson].maxn);
		if (t[p].rson) t[p].maxn = max(t[p].maxn, t[t[p].rson].maxn);
	}
	void apply_rev(int p) { //对以p为根节点的树反转
		if (!p) return ;
		swap(t[p].lson, t[p].rson);
		swap(t[p].lmax, t[p].rmax);
		t[p].rev_tag ^= 1;
	}
	void apply_cov(int p, int c) { //对以p为根节点的树覆盖
		t[p].val = t[p].cov = c;
		t[p].sum = t[p].size * c;
		t[p].lmax = t[p].rmax = max(0, t[p].sum);
		t[p].maxn = max(c, t[p].sum);
		t[p].cov_tag = 1;
	}
	void push_down(int p) { //下传标记
		if (!p) return;
		if (t[p].rev_tag) { //有标记
			if (t[p].lson) apply_rev(t[p].lson);
			if (t[p].rson) apply_rev(t[p].rson);
			t[p].rev_tag = 0;//清空
		}
		if (t[p].cov_tag) { //有标记
			if (t[p].lson) apply_cov(t[p].lson, t[p].cov);
			if (t[p].rson) apply_cov(t[p].rson, t[p].cov);
			t[p].cov_tag = t[p].cov = 0;//清空
		}
	}
	void trash(int p) { //回收以p为根的子树
		if (!p) return;
		trashcan.push(p);
		if (t[p].lson) trash(t[p].lson);//回收左儿子
		if (t[p].rson) trash(t[p].rson);//回收右儿子
	}
	void split_rank(int p, int k, int &x, int &y) { //以第k为界限分裂
		if (!p) {
			x = y = 0;
			return ;
		}
		push_down(p);
		if (t[t[p].lson].size + 1 <= k) { //左边装不下
			x = p;
			split_rank(t[p].rson, k - t[t[p].lson].size - 1, t[p].rson, y);
		}
		else {
			y = p;
			split_rank(t[p].lson, k, x, t[p].lson);
		}
		push_up(p);
	}
	int merge(int x, int y) { //合并
		if (!x || !y) return x + y;
		if (t[x].key <= t[y].key) {
			push_down(x);
			t[x].rson = merge(t[x].rson, y);
			push_up(x);
			return x;
		}
		else {
			push_down(y);
			t[y].lson = merge(x, t[y].lson);
			push_up(y);
			return y;
		}
	}
	int a[N];
	int build(int l, int r) { //构造a数组的平衡树，避免一个一个插入
		if (l == r) return newnode(a[l]);
		int mid = l + r;
		mid >>= 1;
		return merge(build(l, mid), build(mid + 1, r));
	}
	void insert() { //从pos处插入tot个
		int pos, tot;
		cin >> pos >> tot;
		int x, y;
		split_rank(root, pos, x, y);
		for (int i = 1; i <= tot; i++)
			cin >> a[i];
		x = merge(x, build(1, tot));
		root = merge(x, y);
	}
	void delet() { //从pos处删除tot个
		int pos, tot;
		cin >> pos >> tot;
		int x, y, z;
		split_rank(root, pos - 1, x, y);
		split_rank(y, tot, y, z);
		trash(y);
		root = merge(x, z);
	}
	void make_same() { //从pos处覆盖tot个为c
		int pos, tot, c;
		cin >> pos >> tot >> c;
		int x, y, z;
		split_rank(root, pos - 1, x, y);
		split_rank(y, tot, y, z);
		apply_cov(y, c);
		root = merge(merge(x, y), z);
	}
	void Reverse() { //从pos起翻转tot个
		int pos, tot;
		cin >> pos >> tot;
		int x, y, z;
		split_rank(root, pos - 1, x, y);
		split_rank(y, tot, y, z);
		apply_rev(y);
		root = merge(merge(x, y), z);
	}
	void get_sum() { //a到b区间和
		int a, b;
		cin >> a >> b;
		int x, y, z;
		split_rank(root, a - 1, x, y);
		split_rank(y, b, y, z);
		cout << t[y].sum << '\n';
		root = merge(merge(x, y), z);
	}
	void max_sum() { //最大子段和
		cout << t[root].maxn << '\n';
	}
} T;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++)
		cin >> T.a[i];
	T.root = T.build(1, n);
	while (m--) {
		string opt;
		cin >> opt;
		if (opt[0] == 'I') T.insert();
		if (opt[0] == 'D') T.delet();
		if (opt[2] == 'K') T.make_same();
		if (opt[0] == 'R') T.Reverse();
		if (opt[0] == 'G') T.get_sum();
		if (opt[2] == 'X') T.max_sum();
	}
	return 0;
}
