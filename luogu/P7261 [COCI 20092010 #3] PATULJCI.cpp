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
const int MAXN = 3e5 + 5;
int n, m, col,  c[MAXN], blo;
int L[MAXN], R[MAXN], bl[MAXN];
struct Que {
	int l, r, id;
	bool operator < (const Que &oth) {
		if (bl[l] != bl[oth.l]) return bl[l] < bl[oth.l];
		return r < oth.r;
	}
};
std::vector<Que> ask;
int cnt[MAXN], cntsave[MAXN];
int ans[MAXN];
void Solve() {
	cin >> n >> col; blo = std::sqrt(MAXN);
	rep (i, 1, n) {
		cin >> c[i];
		bl[i] = (i - 1) / blo + 1;
	}
	rep (b, 1, bl[n]) {
		L[b] = (b - 1) * blo + 1;
		R[b] = std::min(n, b * blo);
	}
	cin >> m;
	rep (i, 1, m) {
		int l, r; cin >> l >> r;
		ask.push_back({l, r, i});
	}
	std::sort(ask.begin(), ask.end());
	int curl = 0, curr = 0, curblo = 0;
	int lstmx = 0, lstans = 0, curmx = 0, curans = 0;
	for (auto &que : ask) {
		int ql = que.l, qr = que.r;
		if (bl[ql] != curblo) {
			curblo = bl[ql];
			curl = R[curblo] + 1;
			curr = R[curblo];
			lstmx = lstans = curmx = curans = 0;
			Mem(cnt, 0), Mem(cntsave, 0);
		}
		if (bl[ql] == bl[qr]) {
			int tmpans = 0, tmpmx = 0;
			rep (i, ql, qr) {
				int val = c[i];
				++cntsave[val];
				if (cntsave[val] > tmpmx) tmpans = val, tmpmx = cntsave[val];
			}
			ans[que.id] = (tmpmx * 2 > qr - ql + 1 ? tmpans : 0);
			rep (i, ql, qr) cntsave[c[i]] = 0;
			continue;
		}
		while (curr < qr) {
			++curr; int val = c[curr];
			++cnt[val];
			if (cnt[val] > curmx) curans = val, curmx = cnt[val];
		}
		lstmx = curmx, lstans = curans;
		rep (i, ql, curl - 1) {
			cntsave[c[i]] = cnt[c[i]];
		}
		while (curl > ql) {
			--curl; int val = c[curl];
			++cnt[val];
			if (cnt[val] > curmx) curans = val, curmx = cnt[val];
		}
		ans[que.id] = (curmx * 2 > qr - ql + 1 ? curans : 0);
		while (curl <= R[curblo]) {
			int val = c[curl];
			cnt[val] = cntsave[val];
			++curl;
		}
		curans = lstans; curmx = lstmx;
	}
	rep (i, 1, m) {
//		cout << ans[i] << '\n';
		if (ans[i] == 0) cout << "no\n";
		else cout << "yes " << ans[i] << '\n';
	}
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
