// [POI 2008] KLO-Building blocks
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 1e5 + 10;
class FHQ {
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define val(p) (t[p].val)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
#define sum(p) (t[p].sum)
  public:
	struct Node {
		int lson, rson;
		int val, key, size;
		ll sum;
	} t[MAXN];
	void PushUp(int p) {
		if (p == 0) return;
		size(p) = size(ls(p)) + size(rs(p)) + 1;
		sum(p) = sum(ls(p)) + sum(rs(p)) + val(p);
	}
	int cnt, rt;
	void Split(int p, int val, int &x, int &y) {
		if (p == 0) { x = y = 0; return; }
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
		if (x == 0 || y == 0) return x | y;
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
	int NewNode(int val) {
		int x = ++cnt;
		ls(x) = rs(x) = 0;
		size(x) = 1;
		sum(x) = val(x) = val;
		key(x) = rand();
		return x;
	}
	void Insert(int val) {
		int x, y;
		Split(rt, val, x, y);
		rt = Merge(Merge(x, NewNode(val)), y);
	}
	void Delete(int val) {
		int x, y, z;
		Split(rt, val, x, z);
		Split(x, val - 1, x, y);
		y = Merge(ls(y), rs(y));
		rt = Merge(Merge(x, y), z);
	}
	int Kth(int k) { return Kth(rt, k); }
	int Kth(int p, int k) {
		int tmp = size(ls(p)) + 1;
		if (k == tmp) return val(p);
		if (k < tmp) return Kth(ls(p), k);
		return Kth(rs(p), k - tmp);
	}

} T;
int n, k;
int h[MAXN], minl, minr, minmidd;
ll minw = 0x3f3f3f3f3f3f3f3fll;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	for (int i = 1; i <= n; ++i) cin >> h[i];
	for (int i = 1; i <= n; ++i) {
		T.Insert(h[i]);
		if (i < k) continue;
		int l = i - k + 1, r = i;
		int midd = (k % 2 == 0 ? (T.Kth(k / 2) + T.Kth(k / 2 + 1)) / 2 : T.Kth(k / 2 + 1));
		int x, y;
		T.Split(T.rt, midd, x, y);
		ll res = (ll)midd * T.t[x].size - T.t[x].sum + T.t[y].sum - (ll)midd * T.t[y].size;
		if (res < minw) minw = res, minl = l, minr = r, minmidd = midd;
		T.rt = T.Merge(x, y);
		T.Delete(h[l]);
	}
	cout << minw << '\n';
	for (int i = 1; i < minl; ++i) cout << h[i] << '\n';
	for (int i = minl; i <= minr; ++i) cout << minmidd << '\n';
	for (int i = minr + 1; i <= n; ++i) cout << h[i] << '\n';
	return 0;
}
