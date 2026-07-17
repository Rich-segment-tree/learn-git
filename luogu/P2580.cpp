//于是他错误的点名开始了
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
const int N = 1e4 + 10;
int n, m;
class trie {
  private:
	struct node {
		int son[26];
		bool exist, found;
		node() {
			mem(son, -1);
			exist = false;
		}
	} t[N << 5];
	int root, cnt;
	int new_node() {
		return ++cnt;
	}
  public:
	trie(): root(0), cnt(0) {}
	void insert(string s) {
		int p = 0, len = s.size();
		for (int i = 0; i < len; ++i) {
			int c = s[i] - 'a';
			if (t[p].son[c] == -1)
				t[p].son[c] = new_node();
			p = t[p].son[c];
		}
		t[p].exist = true;
	}
	int find(string s) {
		int p = 0, len = s.size();
		for (int i = 0; i < len; ++i) {
			int c = s[i] - 'a';
			if (t[p].son[c] == -1) return 0;
			p = t[p].son[c];
		}
		if (!t[p].exist) return 0;
		if (t[p].found) return -1;
		t[p].found = true;
		return 1;
	}
};
trie T;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	rep(i, 1, n) {
		string s;
		cin >> s;
		T.insert(s);
	}
	cin >> m;
	rep(i, 1, m) {
		string s;
		cin >> s;
		int res = T.find(s);
		if (res == 1)
			cout << "OK\n";
		if (res == 0)
			cout << "WRONG\n";
		if (res == -1)
			cout << "REPEAT\n";
	}
	return 0;
}
