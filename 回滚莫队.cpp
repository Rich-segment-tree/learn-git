// 回滚莫队
#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define rep1(i, a, b) for (auto i = (a), _end_ = (b); (i < _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
#define per1(i, a, b) for (auto i = (a), _end_ = (b); (i > _end_); --i)
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 2e5 + 5;
int n, a[MAXN], m, blo;
int L[MAXN], R[MAXN], bl[MAXN];
struct Que {
	int l, r, id;
	bool operator < (const Que &oth) {
		if (bl[l] != bl[oth.l]) return bl[l] < bl[oth.l];
		return r < oth.r;
	}
};
std::vector<int> values;
std::vector<Que> ask;
int fst[MAXN], lst[MAXN];
int fstsave[MAXN], lstsave[MAXN];
int ans[MAXN];
void Solve() {
	cin >> n; blo = std::sqrt(n);
	rep (i, 1, n) {
		cin >> a[i];
		values.emplace_back(a[i]);
		L[i] = (i - 1) * blo + 1;
		R[i] = std::min(i * blo, n);
		bl[i] = (i - 1) / blo + 1;
	}
	std::sort(values.begin(), values.end());
	values.erase(std::unique(values.begin(), values.end()), values.end());
	rep (i, 1, n)
	a[i] = std::lower_bound(values.begin(), values.end(), a[i]) - values.begin() + 1;
	cin >> m;
	rep (i, 1, m) {
		int l, r; cin >> l >> r;
		ask.push_back({l, r, i});
	}
	std::sort(ask.begin(), ask.end());
	int curl = 1, curr = 0, lstans = 0, curans = 0, curblo = 0;
	for (auto &que : ask) {
		if (bl[que.l] != curblo) {
			curblo = bl[que.l];
			curl = R[curblo] + 1;
			curr = curl - 1;
			lstans = curans = 0;
			Mem(fst, 0), Mem(lst, 0);
			Mem(fstsave, 0), Mem(lstsave, 0);
		}
		int ql = que.l, qr = que.r;
		if (bl[ql] == bl[qr]) {
			int tmpans = 0;
			rep (j, ql, qr) {
				int val = a[j];
				if (!fstsave[val]) fstsave[val] = j;
				else tmpans = std::max(tmpans, j - fstsave[val]);
			}
			ans[que.id] = tmpans;
			rep (j, ql, qr) fstsave[a[j]] = 0;
			continue;
		}
		while (curr < qr) {
			++curr; int val = a[curr];
			if (!fst[val]) fst[val] = curr;
			lst[val] = curr;
			curans = std::max(curans, lst[val] - fst[val]);
		}
		lstans = curans;
		rep (i, ql, curl - 1) {
			int val = a[i];
			fstsave[val] = fst[val];
			lstsave[val] = lst[val];
		}
		while (curl > ql) {
			--curl; int val = a[curl];
			if (!lst[val]) lst[val] = curl;
			fst[val] = curl;
			curans = std::max(curans, lst[val] - fst[val]);
		}
		ans[que.id] = curans;
		while (curl <= R[curblo]) {
			int val = a[curl];
			fst[val] = fstsave[val];
			lst[val] = lstsave[val];
			++curl;
		}
		curans = lstans;
	}
	rep (i, 1, m) cout << ans[i] << '\n';
}
void Clear() {
}
int main() {
	//freopen(".in", "r", stdin);
	//freopen(".out", "w", stdout);
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve();
		//Clear();
	}
	return 0;
}
