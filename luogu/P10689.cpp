//SuperMemo
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 100000 << 1;
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
#define val(p) (t[p].val)
#define minn(p) (t[p].minn)
#define add(p) (t[p].add)
#define rev(p) (t[p].rev)
struct Node {
	int lson, rson;
	int key, size;
	ll val, minn, add;
	bool rev;
} t[MAXN];
int rt, cnt;
int NewNode(ll val) {
	int p = ++cnt;
	ls(p) = rs(p) = 0;
	key(p) = rand();
	size(p) = 1;
	val(p) = minn(p) = val;
	rev(p) = false;
	add(p) = 0;
	return p;
}
void PushUp(int p) {
	if (!p) return;
	size(p) = 1; minn(p) = val(p);
	if (ls(p)) size(p) += size(ls(p)), minn(p) = std::min(minn(p), minn(ls(p)));
	if (rs(p)) size(p) += size(rs(p)), minn(p) = std::min(minn(p), minn(rs(p)));
}
void TreapAdd(int p, ll v) {
	if (!p) return;
	t[p].val += v;
	t[p].minn += v;
	t[p].add += v;
}
void TreapRev(int p) {
	std::swap(ls(p), rs(p));
	rev(p) ^= 1;
}
void PushDown(int p) {
	if (rev(p)) {
		if (ls(p)) TreapRev(ls(p));
		if (rs(p)) TreapRev(rs(p));
		rev(p) = false;
	}
	if (add(p)) {
		if (ls(p)) TreapAdd(ls(p), add(p));
		if (rs(p)) TreapAdd(rs(p), add(p));
		add(p) = 0;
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
void Insert(int p, ll val) {
	int x, y;
	Split(rt, p, x, y);
	rt = Merge(Merge(x, NewNode(val)), y);
}
void Delete(int p) {
	int x, y, z;
	Split(rt, p, x, z);
	Split(x, p - 1, x, y);
	rt = Merge(x, z);
}
void Add(int l, int r, ll val) {
	int x, y, z;
	Split(rt, r, x, z);
	Split(x, l - 1, x, y);
	TreapAdd(y, val);
	rt = Merge(Merge(x, y), z);
}
void Reverse(int l, int r) {
	int x, y, z;
	Split(rt, r, x, z);
	Split(x, l - 1, x, y);
	TreapRev(y);
	rt = Merge(Merge(x, y), z);
}
void Revolve(int l, int r, int t) {
	t %= (r - l + 1); if (t == 0) return;
	int x, y, z, w;
	Split(rt, r, x, w);
	Split(x, l - 1, x, y);
	Split(y, r - l + 1 - t, y, z);
	rt = Merge(Merge(Merge(x, z), y), w);
}
ll MIN(int l, int r) {
	int x, y, z;
	Split(rt, r, x, z);
	Split(x, l - 1, x, y);
	ll res = minn(y);
	rt = Merge(Merge(x, y), z);
	return res;
}

int n, m;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		int x; cin >> x;
		Insert(i - 1, x);
	}
	cin >> m;
	while (m--) {
		std::string op; cin >> op;
		if (op == "ADD") {
			int x, y; ll d;
			cin >> x >> y >> d;
			Add(x, y, d);
		}
		if (op == "REVERSE") {
			int x, y; cin >> x >> y;
			Reverse(x, y);
		}
		if (op == "REVOLVE") {
			int x, y, T; cin >> x >> y >> T;
			Revolve(x, y, T);
		}
		if (op == "INSERT") {
			int x; ll p; cin >> x >> p;
			Insert(x, p);
		}
		if (op == "DELETE") {
			int x; cin >> x;
			Delete(x);
		}
		if (op == "MIN") {
			int x, y; cin >> x >> y;
			cout << MIN(x, y) << '\n';
		}
	}
	return 0;
}
