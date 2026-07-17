#include "headers/basic.h"
const int N = 10;
class TreapProMAx {//维护了许多信息的 treap
	queue<int> trashcan;
	struct Node {
		int lson, rson, size, val, cov, key;
		int rev_tag, cov_tag;
		int sum, lmax, rmax, maxn;
	} t[N];
	int root, cnt;
	int NewNode(int k) {
		int x;
		if (!trashcan.empty()) //先垃圾篓里面找
			x = trashcan.front(), trashcan.pop();
		else x = ++cnt;
		t[x].lson = t[x].rson = t[x].cov = t[x].rev_tag = t[x].cov_tag = 0;
		t[x].size = 1;
		t[x].val = t[x].sum = t[x].maxn = k;
		t[x].lmax = t[x].rmax = max(0, k);
		t[x].key = rand();//随机优先级
		return x;
	}
	void PushUp(int p) {
		if (p == 0) return;
		t[p].size = t[t[p].lson].size + t[t[p].rson].size + 1;
		t[p].sum = t[t[p].lson].sum + t[t[p].rson].sum + t[p].val;
		t[p].lmax = max({t[t[p].lson].lmax, t[t[p].lson].sum + t[p].val + t[t[p].rson].lmax, 0});//与 0 取最大
		t[p].rmax = max({t[t[p].rson].rmax, t[t[p].rson].sum + t[p].val + t[t[p].lson].rmax, 0});
		t[p].maxn = max(t[p].val, t[p].val + t[t[p].lson].rmax + t[t[p].rson].lmax);
		if (t[p].lson)
			t[p].maxn = max(t[p].maxn, t[t[p].lson].maxn);
		if (t[p].rson)
			t[p].maxn = max(t[p].maxn, t[t[p].rson].maxn);
	}
	void Rev(int p) {//对以 p 为根的树反转
		if (p == 0) return;
		swap(t[p].lson, t[p].rson);
		swap(t[p].lmax, t[p].rmax);
		t[p].rev_tag ^= 1;
	}
	void Cov(int p, int c) {//对以 p 为根的树覆盖
		t[p].val = t[p].cov = c;
		t[p].sum = t[p].size * c;
		t[p].lmax = t[p].rmax = max(0, t[p].sum);
		t[p].maxn = max(c, t[p].sum);
		t[p].cov_tag = 1;
	}
	void PushDown(int p) {//下传标记
		if (p == 0) return;
		if (t[p].rev_tag != 0) { //有标记
			if (t[p].lson != 0) Rev(t[p].lson);
			if (t[p].rson != 0) Rev(t[p].rson);
			t[p].rev_tag = 0;//清空
		}
		if (t[p].cov_tag != 0) { //有标记
			if (t[p].lson != 0) Cov(t[p].lson, t[p].cov);
			if (t[p].rson != 0) Cov(t[p].rson, t[p].cov);
			t[p].cov_tag = t[p].cov = 0;//清空
		}
	}
	void Trash(int p) {//回收以 p 为根的子树
		if (p == 0) return;
		trashcan.push(p);
		if (t[p].lson != 0) Trash(t[p].lson); //回收左儿子
		if (t[p].rson != 0) Trash(t[p].rson); //回收右儿子
	}
	void SplitByRank(int p, int k, int &x, int &y) {//以第 k 为界限分裂
		if (p == 0) {
			x = y = 0;
			return;
		}
		PushDown(p);
		if (t[t[p].lson].size + 1 <= k) { //左边装不下
			x = p;
			SplitByRank(t[p].rson, k - t[t[p].lson].size - 1, t[p].rson, y);
		}
		else {
			y = p;
			SplitByRank(t[p].lson, k, x, t[p].lson);
		}
		PushUp(p);
	}
	int Merge(int x, int y) {//合并
		if (x == 0 || y == 0) return x + y;
		if (t[x].key <= t[y].key) {
			PushDown(x);
			t[x].rson = Merge(t[x].rson, y);
			PushUp(x);
			return x;
		}
		else {
			PushDown(y);
			t[y].lson = Merge(x, t[y].lson);
			PushUp(y);
			return y;
		}
	}
	int a[N];
	int Build(int l, int r) {//构造 a 数组的平衡树, 避免一个一个插入
		if (l == r) return NewNode(a[l]);
		int mid = (l + r) >> 1;
		return Merge(Build(l, mid), Build(mid + 1, r));
	}
	void Insert() {//从 pos 处插入 tot 个
		int pos, tot;
		cin >> pos >> tot;
		int x, y;
		SplitByRank(root, pos, x, y);
		rep(i, 1, tot) cin >> a[i];
		x = Merge(x, Build(1, tot));
		root = Merge(x, y);
	}
	void Delete() {//从 pos 处删除 tot 个
		int pos, tot;
		cin >> pos >> tot;
		int x, y, z;
		SplitByRank(root, pos - 1, x, y);
		SplitByRank(y, tot, y, z);
		Trash(y);
		root = Merge(x, z);
	}
	void MakeSame() {//从 pos 处覆盖 tot 个 c
		int pos, tot, c;
		cin >> pos >> tot >> c;
		int x, y, z;
		SplitByRank(root, pos - 1, x, y);
		SplitByRank(y, tot, y, z);
		Cov(y, c);
		root = Merge(Merge(x, y), z);
	}
	void Reverse() {//从 pos 起翻转 tot 个
		int pos, tot;
		cin >> pos >> tot;
		int x, y, z;
		SplitByRank(root, pos - 1, x, y);
		SplitByRank(y, tot, y, z);
		Rev(y);
		root = Merge(Merge(x, y), z);
	}
	void GetSum() {// a 到 b 区间和
		int a, b;
		cin >> a >> b;
		int x, y, z;
		SplitByRank(root, a - 1, x, y);
		SplitByRank(y, b, y, z);
		cout << t[y].sum << '\n';
		root = Merge(Merge(x, y), z);
	}
	void GetMax() {//最大子段和
		cout << t[root].maxn << '\n';
	}
};
