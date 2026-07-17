// [HNOI2011] 括号修复 / [JSOI2011] 括号序列
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e5 + 10;
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
#define val(p) (t[p].val)
#define premax(p) (t[p].premax)
#define premin(p) (t[p].premin)
#define sufmax(p) (t[p].sufmax)
#define sufmin(p) (t[p].sufmin)
#define sum(p) (t[p].sum)
#define rev(p) (t[p].rev)
#define invert(p) (t[p].invert)
#define cov(p) (t[p].cov)
struct Node {
	int lson, rson;
	int key, size, val;
	int premax, premin, sufmax, sufmin;
	int sum;

	bool rev, invert;
	int cov;
} t[MAXN << 1];
int rt, cnt;
int NewNode(int val) {
	int p = ++cnt;
	ls(p) = rs(p) = 0;
	key(p) = rand(); size(p) = 1;
	sum(p) = val(p) = val;
	if (val == 1) premax(p) = sufmax(p) = val;
	else premin(p) = sufmin(p) = val;
	rev(p) = invert(p) = false;
	cov(p) = 0;
	return p;
}
void PushUp(int p) {
	size(p) = size(ls(p)) + size(rs(p)) + 1;
	sum(p) = sum(ls(p)) + sum(rs(p)) + val(p);
	premax(p) = std::max(premax(ls(p)), sum(ls(p)) + val(p) + premax(rs(p)));
	premin(p) = std::min(premin(ls(p)), sum(ls(p)) + val(p) + premin(rs(p)));
	sufmax(p) = std::max(sufmax(rs(p)), sum(rs(p)) + val(p) + sufmax(ls(p)));
	sufmin(p) = std::min(sufmin(rs(p)), sum(rs(p)) + val(p) + sufmin(ls(p)));
}
void ApplyRev(int p) {
	std::swap(ls(p), rs(p));
	std::swap(premax(p), sufmax(p));
	std::swap(premin(p), sufmin(p));
	rev(p) ^= 1;
}
void ApplyCov(int p, int k) {
	val(p) = cov(p) = k;
	sum(p) = size(p) * k;
	rev(p) = invert(p) = 0;
	if (k == 1) {
		premax(p) = sufmax(p) = sum(p);
		premin(p) = sufmin(p) = 0;
	}
	else {
		premax(p) = sufmax(p) = 0;
		premin(p) = sufmin(p) = sum(p);
	}
}
void ApplyInvert(int p) {
	val(p) = -val(p);
	sum(p) = -sum(p);
	int x = premax(p), y = premin(p);
	premin(p) = -x, premax(p) = -y;
	x = sufmax(p), y = sufmin(p);
	sufmin(p) = -x, sufmax(p) = -y;
	invert(p) ^= 1;
	cov(p) = -cov(p);
}
void PushDown(int p) {
	if (invert(p)) {
		if (ls(p)) ApplyInvert(ls(p));
		if (rs(p)) ApplyInvert(rs(p));
		invert(p) = 0;
	}
	if (cov(p)) {
		if (ls(p)) ApplyCov(ls(p), cov(p));
		if (rs(p)) ApplyCov(rs(p), cov(p));
		cov(p) = 0;
	}
	if (rev(p)) {
		if (ls(p)) ApplyRev(ls(p));
		if (rs(p)) ApplyRev(rs(p));
		rev(p) = 0;
	}
}
void Split(int p, int k, int &x, int &y) {
	if (!p) { x = y = 0; return; }
	PushDown(p);
	if (size(ls(p)) + 1 <= k) {
		x = p;
		Split(rs(p), k - size(ls(p)) - 1, rs(p), y);
	}
	else {
		y = p;
		Split(ls(p), k, x, ls(p));
	}
	PushUp(p);
}
int Merge(int x, int y) {
	if (!x || !y) return x | y;
	PushDown(x), PushDown(y);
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
void Replace(int l, int r, int k) {
	int x, y, z;
	Split(rt, r, x, z);
	Split(x, l - 1, x, y);
	ApplyCov(y, k);
	rt = Merge(Merge(x, y), z);
}
void Swap(int l, int r) {
	int x, y, z;
	Split(rt, r, x, z);
	Split(x, l - 1, x, y);
	ApplyRev(y);
	rt = Merge(Merge(x, y), z);
}
void Invert(int l, int r) {
	int x, y, z;
	Split(rt, r, x, z);
	Split(x, l - 1, x, y);
	ApplyInvert(y);
	rt = Merge(Merge(x, y), z);
}
int Query(int l, int r) {
	int x, y, z;
	Split(rt, r, x, z);
	Split(x, l - 1, x, y);
	int tmp = premax(y);
	int res = (tmp & 1) ? (tmp >> 1) + 1 : (tmp >> 1);
	tmp = abs(sufmin(y));
	res += (tmp & 1) ? (tmp >> 1) + 1 : (tmp >> 1);
	rt = Merge(Merge(x, y), z);
	return res;
}
void Dfs(int p) {
	PushDown(p);
	if (ls(p)) Dfs(ls(p));
	cout << val(p);
	if (rs(p)) Dfs(rs(p));
}
int n, q;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> q;
	for (int i = 1; i <= n; ++i) {
		char ch; cin >> ch;
		rt = Merge(rt, NewNode(ch == ')' ? 1 : -1));
	}
	while (q--) {
		char op[10]; cin >> op;
		int a, b; char c;
		cin >> a >> b;
		if (op[0] == 'R') {
			cin >> c;
			Replace(a, b, c == ')' ? 1 : -1);
			//	Dfs(rt); cout << '\n';
		}
		if (op[0] == 'S') {
			Swap(a, b);
			//	Dfs(rt); cout << '\n';
		}
		if (op[0] == 'I') {
			Invert(a, b);
			//	Dfs(rt); cout << '\n';
		}
		if (op[0] == 'Q')
			cout << Query(a, b) << '\n';
	}
	return 0;
}
