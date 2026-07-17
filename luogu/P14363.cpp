#include <bits/stdc++.h>
using std::cin;
using std::cout;

const int MAXTRIE = 8e6 + 10, MAXS = 5e6 + 10;
int n, q;
struct Trie {
	struct Node {
		int fail;
		int son[27];
		int num, now;
	} t[MAXTRIE];
	int cnt = 0;
	void Insert(const char *s) {
		int p = 0;
		for (int i = 1; s[i]; ++i) {
			int c = s[i] - 'a';
			if (!t[p].son[c]) t[p].son[c] = ++cnt;
			p = t[p].son[c];
		}
		++t[p].num;
	}
	void Build() {
		std::queue<int> q;
		for (int i = 0; i < 27; ++i)
			if (t[0].son[i]) q.push(t[0].son[i]);
		while (!q.empty()) {
			int p = q.front(); q.pop();
			for (int i = 0; i < 27; ++i) {
				if (t[p].son[i])
					t[t[p].son[i]].fail = t[t[p].fail].son[i], q.push(t[p].son[i]);
				else t[p].son[i] = t[t[p].fail].son[i];
			}
		}
	}
	int Query(const char *s, const int now) {
		int p = 0, res = 0;
		for (int i = 1; s[i]; ++i) {
			p = t[p].son[s[i] - 'a'];
			for (int pp = p; pp && t[pp].now != now; pp = t[pp].fail) {
				res += t[pp].num; t[pp].now = now;
			}
		}
		return res;
	}
} T;
char s1[MAXS], s2[MAXS];
char s[MAXTRIE];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> q;
	for (int case_ = 1; case_ <= n; ++case_) {
		cin >> (s1 + 1) >> (s2 + 1);
		int len = strlen(s1 + 1);
		int x = 0, y = len + 1;
		for (int i = 1; i <= len; ++i) {
			if (s1[i] != s2[i]) break;
			x = i;
		}
		if (x == len) continue;
		for (int i = len; i >= 1; --i) {
			if (s1[i] != s2[i]) break;
			y = i;
		}
		int cnt = 0;
		for (int i = 1; i <= x; ++i) s[++cnt] = s1[i];
		s[++cnt] = ('z' + 1);
		for (int i = x + 1; i <= y - 1; ++i) s[++cnt] = s1[i];
		for (int i = x + 1; i <= y - 1; ++i) s[++cnt] = s2[i];
		s[++cnt] = ('z' + 1);
		for (int i = y; i <= len; ++i) s[++cnt] = s2[i];
		s[++cnt] = '\0';
		T.Insert(s);
	}
	T.Build();
	for (int case_ = 1; case_ <= q; ++case_) {
		cin >> (s1 + 1) >> (s2 + 1);
		int len = strlen(s1 + 1);
		int len1 = strlen(s2 + 1);
		if (len != len1) {
			cout << "0\n";
			continue;
		}
		int x = 0, y = len + 1;
		for (int i = 1; i <= len; ++i) {
			if (s1[i] != s2[i]) break;
			x = i;
		}
		for (int i = len; i >= 1; --i) {
			if (s1[i] != s2[i]) break;
			y = i;
		}
		int cnt = 0;
		for (int i = 1; i <= x; ++i) s[++cnt] = s1[i];
		s[++cnt] = ('z' + 1);
		for (int i = x + 1; i <= y - 1; ++i) s[++cnt] = s1[i];
		for (int i = x + 1; i <= y - 1; ++i) s[++cnt] = s2[i];
		s[++cnt] = ('z' + 1);
		for (int i = y; i <= len; ++i) s[++cnt] = s2[i];
		s[++cnt] = '\0';
		cout << T.Query(s, case_) << '\n';
	}
	return 0;
}
