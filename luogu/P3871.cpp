//[TJOI2010] 中位数
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e5 + 1e4 + 10;
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
#define val(p) (t[p].val)
struct Node {
	int lson, rson;
	int key, size, val;
} t[MAXN];
int rt, cnt;
int NewNode(int val) {
	int p = ++cnt;
	ls(p) = rs(p) = 0;
	key(p) = rand();
	size(p) = 1;
	val(p) = val;
	return p;
}
void PushUp(int p) {
	size(p) = 1;
	if (ls(p)) size(p) += size(ls(p));
	if (rs(p)) size(p) += size(rs(p));
}
void Split(int p, int val, int &x, int &y) {
	if (!p) { x = y = 0; return; }
	if (val(p) <= val) {
		x = p;
		Split(rs(p), val, rs(p), y);
	}
	else {
		y = p;
		Split(ls(p), val, x, ls(p));
	}
	PushUp(p);
}
int Merge(int x, int y) {
	if (!x || !y) return x | y;
	if (key(x) > key(y)) {
		rs(x) = Merge(rs(x), y);
		PushUp(x);
		return x;
	}
	else {
		ls(y) = Merge(x, ls(y));
		PushUp(y);
		return y;
	}
}
int Kth(int p, int k) {
	int tmp = size(ls(p)) + 1;
	if (k == tmp) return val(p);
	if (k < tmp) return Kth(ls(p), k);
	return Kth(rs(p), k - tmp);
}
void Insert(int val) {
	int x, y;
	Split(rt, val, x, y);
	rt = Merge(Merge(x, NewNode(val)), y);
}
int n, m;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		int x; cin >> x;
		Insert(x);
	}
	cin >> m;
	while (m--) {
		char op[5]; cin >> op;
		if (op[0] == 'a') {
			int x; cin >> x;
			Insert(x);
		}
		else {
			if (size(rt) % 2 == 0)
				cout << Kth(rt, size(rt) / 2) << '\n';
			else
				cout << Kth(rt, size(rt) / 2 + 1) << '\n';
		}
	}
	return 0;
}
