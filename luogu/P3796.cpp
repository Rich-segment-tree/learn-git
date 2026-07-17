#include <bits/stdc++.h>
using std::cin;
using std::cout;

const int MAXN = 1e6 + 5;
int n;
char s[151][71], len[151];
int ans[151];
char t[MAXN];
struct Trie {
	struct Node {
		int fail;
		int son[26];
		int end;
	} t[151 * 71];
	int cnt;
	void Clear() {
		cnt = 0;
		memset(t, 0, sizeof t);
	}
	void Insert(const char *s, int len, int num) {
		int p = 0;
		for (int i = 1; i <= len; ++i) {
			if (!t[p].son[s[i] - 'a'])
				t[p].son[s[i] - 'a'] = ++cnt;
			p = t[p].son[s[i] - 'a'];
		};
		t[p].end = num;
	}
	void Build() {
		std::queue<int> q;
		for (int i = 0; i < 26; ++i)
			if (t[0].son[i])
				q.push(t[0].son[i]);
		while (!q.empty()) {
			int p = q.front(); q.pop();
			for (int i = 0; i < 26; ++i)
				if (t[p].son[i]) {
					t[t[p].son[i]].fail = t[t[p].fail].son[i];
					q.push(t[p].son[i]);
				}
				else
					t[p].son[i] = t[t[p].fail].son[i];
		}
	}
	void Query(const char *s, int len) {
		int p = 0;
		for (int i = 1; i <= len; ++i) {
			p = t[p].son[s[i] - 'a'];
			for (int pp = p; pp; pp = t[pp].fail)
				++ans[t[pp].end];
		}
	}
} T;
void Init() {
	T.Clear();
	memset(s, 0, sizeof s);
	memset(len, 0, sizeof len);
	memset(t, 0, sizeof t);
	memset(ans, 0, sizeof ans);
}
void Solve() {
	for (int i = 1; i <= n; ++i) {
		cin >> (s[i] + 1);
		len[i] = strlen(s[i] + 1);
		T.Insert(s[i], len[i], i);
	}
	T.Build();
	cin >> (t + 1);
	int l = strlen(t + 1);
	T.Query(t, l);
	int maxans = 0;
	for (int i = 1; i <= n; ++i) {
		if (ans[i] > maxans) maxans = ans[i];
	}
	cout << maxans << '\n';
	for (int i = 1; i <= n; ++i) {
		if (ans[i] == maxans)
			cout << (s[i] + 1) << '\n';
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	while (cin >> n, n) {
		Init();
		Solve();
	}
	return 0;
}
