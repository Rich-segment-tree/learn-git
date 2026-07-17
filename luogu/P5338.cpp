#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 2e6 + 10, MAXM = 1e5 + 10;
struct Value {
	int ac, tim;
	bool operator <= (const Value &oth) {
		if (ac != oth.ac) return ac >= oth.ac;
		return tim <= oth.tim;
	}
} a[MAXM];
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
#define val(p) (t[p].val)
struct Node {
	int lson, rson;
	int key, size;
	Value val;
} t[MAXN];
int rt, cnt;
int NewNode(Value val) {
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
void Split(int p, Value val, int &x, int &y) {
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
void Insert(Value val) {
	int x, y;
	Split(rt, val, x, y);
	rt = Merge(Merge(x, NewNode(val)), y);
}
void Delete(Value val) {
	auto val1 = val; val1.tim--;
	int x, y, z;
	Split(rt, val, x, z);
	Split(x, val1, x, y);
	y = Merge(ls(y), rs(y));
	rt = Merge(Merge(x, y), z);
}
int Ask(Value val) {
	int x, y;
	val.tim--;
	Split(rt, val, x, y);
	int res = size(x) + 1;
	rt = Merge(x, y);
	return res - 1;
}
typedef unsigned int ui ;
ui randNum(ui& seed, ui last, const ui m) {
	seed = seed * 17 + last ; return seed % m + 1;
}
ui seed, last;
int n, m;
void Clear() {
	rt = cnt = 0;
}
void Solve() {
	cin >> m >> n >> seed;
	for (int i = 1; i <= m; ++i) {
		a[i] = {0, 0};
		Insert(a[i]);
	}
	for (int i = 1; i <= n; ++i) {
		auto ria = randNum(seed, last, m);
		auto rib = randNum(seed, last, m);
		Delete(a[ria]);
		a[ria].ac++, a[ria].tim += rib;
		Insert(a[ria]);
		last = Ask(a[ria]);
		cout << last << '\n';
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int T; cin >> T;
	while (T--) {
		Clear();
		Solve();
	}
	return 0;
}
