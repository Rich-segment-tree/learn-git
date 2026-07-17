// [AHOI2006] 文本编辑器
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = (1 << 21) + 10;
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
#define val(p) (t[p].val)
#define rotate(p) (t[p].rotate)
struct Node {
	int lson, rson;
	int key, size;
	bool rotate;
	char val;
} t[MAXN];
int rt, cnt;
int NewNode(char val) {
	int x = ++cnt;
	ls(x) = rs(x) = 0;
	size(x) = 1;
	val(x) = val;
	key(x) = rand();
	rotate(x) = 0;
	return x;
}
void PushUp(int p) {
	size(p) = size(ls(p)) + size(rs(p)) + 1;
}
void PushDown(int p) {
	if (rotate(p)) {
		std::swap(ls(p), rs(p));
		if (ls(p)) rotate(ls(p)) ^= 1;
		if (rs(p)) rotate(rs(p)) ^= 1;
		rotate(p) = 0;
	}
}
void SplitByRank(int p, int k, int &x, int &y) {
	if (p == 0) { x = y = 0; return; }
	PushDown(p);
	if (size(ls(p)) + 1 <= k) {
		x = p;
		SplitByRank(rs(p), k - size(ls(p)) - 1, rs(p), y);
	}
	else {
		y = p;
		SplitByRank(ls(p), k, x, ls(p));
	}
	PushUp(p);
}
int Merge(int x, int y) {
	if (x == 0 || y == 0) return x | y;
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
void Dfs(int p) {
	if (!p) return;
	PushDown(p);
	Dfs(ls(p));
	cout << t[p].val;
	Dfs(rs(p));
}
int pos;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int T; cin >> T;
	while (T--) {
		char op[10];
		cin >> op;
		if (op[0] == 'M') cin >> pos;
		if (op[0] == 'I') {
			int len, x, y; cin >> len;
			SplitByRank(rt, pos, x, y);
			char ch = cin.get();
			for (int i = 1; i <= len; ++i) {
				ch = cin.get();
				x = Merge(x, NewNode(ch));
			}
			rt = Merge(x, y);
		}
		if (op[0] == 'D') {
			int len, x, y, z; cin >> len;
			SplitByRank(rt, pos, x, y);
			SplitByRank(y, len, y, z);
			rt = Merge(x, z);
		}
		if (op[0] == 'R') {
			int len, x, y, z; cin >> len;
			SplitByRank(rt, pos, x, y);
			SplitByRank(y, len, y, z);
			rotate(y) ^= 1;
			rt = Merge(x, Merge(y, z));
		}
		if (op[0] == 'G') {
			int x, y, z;
			SplitByRank(rt, pos, x, y);
			SplitByRank(y, 1, y, z);
			if (val(y) != '\n') cout << val(y);
			cout << '\n';
			rt = Merge(x, Merge(y, z));
		}
		if (op[0] == 'P') --pos;
		if (op[0] == 'N') ++pos;
	}
	return 0;
}
