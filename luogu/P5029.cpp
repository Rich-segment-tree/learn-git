//T'ill It's Over
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXK = 1e5 + 5, MAXM = 2e4 + 5, inf = 0x3f3f3f3f;
const int MAXP = MAXK * 4 * 2 + 2 * MAXM;
const int MAXE = (MAXP + MAXK * 2 + MAXM * 35) * 2;
int n, m, k;
struct Edge {
	int v, nx, cap;
} e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], w}, h[u] = idx++;
	e[idx] = {u, h[v], 0}, h[v] = idx++;
}
#define ls (t[p].lso)
#define rs (t[p].rso)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
	int lso, rso;
} t[MAXP];
int rtout, rtin, cnt;
int out[MAXK], in[MAXK];
void BuildTreeo(int p, int l, int r) {
	if (l == r) {
		out[l] = p;
		return;
	}
	if (!ls) ls = ++cnt;
	if (!rs) rs = ++cnt;
	BuildTreeo(lson), BuildTreeo(rson);
	AddEdge(ls, p, inf), AddEdge(rs, p, inf);
}
void BuildTreei(int p, int l, int r) {
	if (l == r) {
		in[l] = p;
		return;
	}
	if (!ls) ls = ++cnt;
	if (!rs) rs = ++cnt;
	BuildTreei(lson), BuildTreei(rson);
	AddEdge(p, ls, inf), AddEdge(p, rs, inf);
}
void Modify1(int p, int l, int r, int u, int x, int y, int w) {
	if (x <= l && r <= y) { AddEdge(u, p, w); return; }
	if (x <= mid) Modify1(lson, u, x, y, w);
	if (y > mid) Modify1(rson, u, x, y, w);
}
void Modify2(int p, int l, int r, int x, int y, int v, int w) {
	if (x <= l && r <= y) { AddEdge(p, v, w); return; }
	if (x <= mid) Modify2(lson, x, y, v, w);
	if (y > mid) Modify2(rson, x, y, v, w);
}
int S, T;
int dep[MAXP];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; dep[S] = 1; q.push(S);
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v;
			if (!dep[v] && e[i].cap) {
				dep[v] = dep[u] + 1;
				q.push(v);
			}
		}
	}
	return dep[T] != 0;
}
int lst[MAXP];
int Dfs(int u, int flow) {
	if (u == T || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v;
		if (dep[v] == dep[u] + 1 && e[i].cap) {
			int tmp = Dfs(v, std::min(e[i].cap, flow));
			if (!tmp) continue;
			e[i].cap -= tmp;
			e[i ^ 1].cap += tmp;
			res += tmp; flow -= tmp;
			if (!flow) break;
		}
	}
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n >> m >> k;
	BuildTreeo(rtout = ++cnt, 1, k);
	BuildTreei(rtin = ++cnt, 1, k);
	for (int i = 1; i <= k; ++i)
		AddEdge(in[i], out[i], inf);
	while (m--) {
		int op, l; cin >> op >> l;
		int ru = ++cnt, chu = ++cnt;
		if (op == 1) {
			int a, b; cin >> a >> b;
			AddEdge(out[a], ru, inf);
			AddEdge(ru, chu, l);
			AddEdge(chu, in[b], inf);
		}
		if (op == 2) {
			int a1, a2, b1;
			cin >> a1 >> a2 >> b1;
			Modify2(rtout, 1, k, a1, a2, ru, inf);
			AddEdge(ru, chu, l);
			AddEdge(chu, in[b1], inf);
		}
		if (op == 3) {
			int a1, b1, b2;
			cin >> a1 >> b1 >> b2;
			AddEdge(out[a1], ru, inf);
			AddEdge(ru, chu, l);
			Modify1(rtin, 1, k, chu, b1, b2, inf);
		}
		if (op == 4) {
			int a1, a2, b1, b2;
			cin >> a1 >> a2 >> b1 >> b2;
			Modify2(rtout, 1, k, a1, a2, ru, inf);
			AddEdge(ru, chu, l);
			Modify1(rtin, 1, k, chu, b1, b2, inf);
		}
	}
	S = ++cnt, T = ++cnt;
	AddEdge(S, out[1], n);
	AddEdge(in[k], T, inf);
	int ans = 0;
	while (Bfs()) {
		memcpy(lst, h, sizeof h);
		ans += Dfs(S, inf);
	}
	cout << ans;
	return 0;
}
