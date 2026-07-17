#include <bits/stdc++.h>
using std::cin;
using std::cout;

const int MAXN = 2e6 + 5, MAXTRIE = 5e5 + 5;
int n;
char s[MAXN];
int ans[MAXN];
int in[MAXTRIE];
struct Trie {
	struct Node {
		int fail;
		int son[26];
		int num;
		int vis;
	} t[MAXTRIE];
	int cnt;
	Trie() { cnt = 0; }
	void Clear() { cnt = 0; }
	int NewNode() {
		int p = ++cnt;
		t[p].fail = t[p].num = t[p].vis = 0;
		memset(t[p].son, 0, sizeof t[p].son);
		return p;
	}
	void Insert(const char *s) {
		int p = 0;
		for (int i = 1; s[i]; ++i) {
			int &son = t[p].son[s[i] - 'a'];
			if (!son) son = NewNode();
			p = son;
		}
		++t[p].num;
	}
	void Build() {
		std::queue<int> q;
		for (int i = 0; i < 26; ++i)
			if (t[0].son[i])
				q.push(t[0].son[i]);
		while (!q.empty()) {
			int p = q.front(); q.pop();
			for (int i = 0; i < 26; ++i) {
				int &son = t[p].son[i];
				if (son) {
					t[son].fail = t[t[p].fail].son[i];
					q.push(son);
					++in[t[son].fail];
				}
				else son = t[t[p].fail].son[i];
			}
		}
		for (int i = 1; i <= cnt; ++i)
			if (!in[i]) q.push(i);
		while (!q.empty()) {
			int p = q.front(); q.pop();
			int f = t[p].fail;
			if (!f) continue;
			t[f].num += t[p].num;
			if (!--in[f]) q.push(f);
		}
	}
	int Query(const char *s) {
		int p = 0, res = 0;
		for (int i = 1; s[i]; ++i) {
			p = t[p].son[s[i] - 'a'];
			res += t[p].num;
		}
		return res;
	}
	int Query2(const char *s) { // 在不拓扑的情况下。
		int p = 0, res = 0;
		static int mark = 0;
		++mark;
		for (int i = 1; s[i]; ++i) {
			p = t[p].son[s[i] - 'a'];
			for (int pp = p; pp && t[pp].vis != mark; pp = t[pp].fail)
				res += t[pp].num, t[pp].vis = mark;
		}
		return res;
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> (s + 1);
		T.Insert(s);
	}
	T.Build();
	cin >> (s + 1);
	T.Query(s);
	return 0;
}
