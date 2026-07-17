#include <bits/stdc++.h>
using std::cin;
using std::cout;

const int MAXN = 1e6 + 5;
int n, ans;
char t[MAXN];
struct Trie {
	struct Node {
		int fail;
		int son[26];
		int end;
	} t[MAXN];
	int cnt;
	void Insert(const char *s, int len) {
		int p = 0;
		for (int i = 1; i <= len; ++i) {
			int c = s[i] - 'a';
			if (!t[p].son[c]) t[p].son[c] = ++cnt;
			p = t[p].son[c];
		}
		++t[p].end;
	}
	void Build() {
		std::queue<int> q;
		for (int i = 0; i < 26; ++i)
			if (t[0].son[i]) q.push(t[0].son[i]);
		while (!q.empty()) {
			int p = q.front(); q.pop();
			//	t[p].end += t[t[p].fail].end;
			for (int i = 0; i < 26; ++i) {
				if (t[p].son[i]) {
					t[t[p].son[i]].fail = t[t[p].fail].son[i];
					q.push(t[p].son[i]);
				}
				else t[p].son[i] = t[t[p].fail].son[i];
			}
		}
	}
	void Query(const char *s, int len) {
		int p = 0;
		for (int i = 1; i <= len; ++i) {
			p = t[p].son[s[i] - 'a'];
			for (int pp = p; pp && t[pp].end != -1; pp = t[pp].fail)
				ans += t[pp].end, t[pp].end = -1;
		}
	}
} T;
char s[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> (s + 1);
		T.Insert(s, strlen(s + 1));
	}
	T.Build();
	cin >> (t + 1);
	T.Query(t, strlen(t + 1));
	cout << ans;
	return 0;
}
