//[USACO08DEC] Secret Message G
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const int N = 5e5 + 10;
const int MAXB = 1e4 + 10, MAXC = MAXB;
class Trie {
  private:
	struct Node {
		int son[2];
		int end, pass;
		Node() {
			son[0] = son[1] = -1;
			pass = end = 0;
		}
	} t_[N];
	int cnt_;
	int NewNode() { return ++cnt_; }
  public:
	void Insert(int a[], int len) {
		int p = 0;
		rep(i, 1, len) {
			if (t_[p].son[a[i]] == -1)
				t_[p].son[a[i]] = NewNode();
			p = t_[p].son[a[i]];
			++t_[p].pass;
		}
		++t_[p].end;
	}
	int Find(int a[], int len) {
		int p = 0, ans = 0;
		rep(i, 1, len) {
			if (t_[p].son[a[i]] == -1)
				return ans;
			p = t_[p].son[a[i]];
			ans += t_[p].end;
		}
		ans += t_[p].pass;
		ans -= t_[p].end;
		return ans;
	}
} T;
int m, n;
int b[MAXB], c[MAXC];
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> m >> n;
	while (m--) {
		int len;
		cin >> len;
		rep(i, 1, len) cin >> b[i];
		T.Insert(b, len);
	}
	while (n--) {
		int len;
		cin >> len;
		rep(i, 1, len) cin >> c[i];
		cout << T.Find(c, len) << '\n';
	}
	return 0;
}