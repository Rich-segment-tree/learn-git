#include <bits/stdc++.h>
#include <cstring>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 3005, MAXA = 100005;
const int MAXP = MAXN + 5, MAXE = (MAXN * MAXN / 4 + MAXN) * 2; // 只存奇数->偶数的边
const int inf = 0x3f3f3f3f;
int n, a[MAXN], s, t;

std::bitset<MAXA << 1> ispri;
void Init() {
	ispri.set();
	ispri[0] = ispri[1] = 0;
	for (int i = 2; i * i <= 200000; ++i)
		if (ispri[i])
			for (int j = i * i; j <= 200000; j += i)
				ispri[j] = false;
}

struct Chain {
	struct Edge {
		int v, nx, cap;
	} e[MAXE];
	int h[MAXP], idx;
	Chain() { memset(h, -1, sizeof h), idx = 0; }
	void AddEdge(int u, int v, int w) {
		e[idx] = {v, h[u], w}; h[u] = idx++;
		e[idx] = {u, h[v], 0}; h[v] = idx++;
	}
} C;

int dep[MAXP];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; q.push(s), dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int &v = C.e[i].v, &cap = C.e[i].cap;
			if (!dep[v] && cap) {
				dep[v] = dep[u] + 1;
				if (v == t) return true;
				q.push(v);
			}
		}
	}
	return false;
}

int lst[MAXP];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = C.e[i].nx) {
		int &v = C.e[i].v, &cap = C.e[i].cap;
		if (dep[v] == dep[u] + 1 && cap) {
			int x = Dfs(v, std::min(flow, cap));
			if (x) {
				cap -= x;
				C.e[i ^ 1].cap += x;
				res += x;
				flow -= x;
				if (!flow) break;
			}
		}
	}
	return res;
}

int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	Init();

	// 处理重复的 1：只保留一个
	int b[MAXN], m = 0;
	bool has_one = false;
	for (int i = 1; i <= n; ++i) {
		if (a[i] == 1) {
			if (!has_one) {
				has_one = true;
				b[++m] = 1;
			}
		} else {
			b[++m] = a[i];
		}
	}
	n = m;
	for (int i = 1; i <= n; ++i) a[i] = b[i];
	
	s = 0, t = n + 1;

	for (int i = 1; i <= n; ++i) {
		if (a[i] % 2 == 1)
			C.AddEdge(s, i, 1);
		else
			C.AddEdge(i, t, 1);
	}

	for (int i = 1; i <= n; ++i) {
		if (a[i] % 2 == 0) continue;
		for (int j = 1; j <= n; ++j) {
			if (a[j] % 2 == 1) continue;
			if (ispri[a[i] + a[j]])
				C.AddEdge(i, j, inf);
		}
	}

	int ans = 0;
	while (Bfs()) {
		for (int i = 0; i <= t; ++i) lst[i] = C.h[i];
		ans += Dfs(s, inf);
	}
	cout << n - ans;
	return 0;
}