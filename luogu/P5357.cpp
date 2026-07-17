#include <bits/stdc++.h>
using std::cin;
using std::cout;

const int MAXN = 2e6 + 5, MAXTRIE = 5e5 + 5;
int n;
char s[MAXN];
int ans[MAXN];
int Map[MAXN];
int in[MAXTRIE];
struct Trie {
	struct Node {
		int fail;
		int son[26];
		int end;
		int ans;
	} t[MAXTRIE];
	int cnt;
	void Insert(const char *s, int id) {
		int p = 0;
		for (int i = 1; s[i]; ++i) {
			if (!t[p].son[s[i] - 'a']) t[p].son[s[i] - 'a'] = ++cnt;
			p = t[p].son[s[i] - 'a'];
		}
		if (!t[p].end) t[p].end = id, Map[id] = id;
		else Map[id] = t[p].end;
	}
	void Build() {
		std::queue<int> q;
		for (int i = 0; i < 26; ++i) {
			if (t[0].son[i]) q.push(t[0].son[i]);
		}
		while (!q.empty()) {
			int p = q.front(); q.pop();
			for (int i = 0; i < 26; ++i) {
				if (t[p].son[i]) {
					t[t[p].son[i]].fail = t[t[p].fail].son[i];
					q.push(t[p].son[i]);
					++in[t[t[p].son[i]].fail];
				}
				else t[p].son[i] = t[t[p].fail].son[i];
			}
		}
	}
	void Query(const char *s) {
		int p = 0;
		for (int i = 1; s[i]; ++i) {
			p = t[p].son[s[i] - 'a'];
			t[p].ans++;
		}
	}
	void Topo() {
		std::queue<int> q;
		for (int i = 1; i <= cnt; ++i) if (!in[i]) q.push(i);
		while (!q.empty()) {
			int p = q.front(); q.pop();
			ans[t[p].end] = t[p].ans;
			t[t[p].fail].ans += t[p].ans;
			--in[t[p].fail];
			if (!in[t[p].fail]) q.push(t[p].fail);
		}
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> (s + 1);
		T.Insert(s, i);
	}
	T.Build();
	cin >> (s + 1);
	T.Query(s);
	T.Topo();
	for (int i = 1; i <= n; ++i) cout << ans[Map[i]] << '\n';
	return 0;
}
