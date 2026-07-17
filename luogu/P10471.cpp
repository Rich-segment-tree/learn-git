//最大异或对 The XOR Largest Pair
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
#define Lowbit(x) ((x) & (-(x)))
#define Bin(i) (1 << (i))
#define SetBit(x, i) ((x) | Bin(i))
#define ClearBit(x, i) ((x) & (~ Bin(i)))
#define FlipBit(x, i) ((x) ^ Bin(i))
#define GetBit(x, i) (((x) >> (i)) & 1)
#define CheckAdjacent1(x) ((x) & ((x) >> 1))
const int N = 1e5 + 10;
int n, a[N];
class Trie {
  private:
	struct Node {
		int son[2];
		bool end;
		Node() {
			son[0] = son[1] = -1;
		}
	} t_[N << 5];
	int cnt_;
	int NewNode() { return ++cnt_; }
  public:
	void Insert(int x) {
		int p = 0;
		pre(i, 31, 0) {
			int t = GetBit(x, i);
			if (t_[p].son[t] == -1)
				t_[p].son[t] = NewNode();
			p = t_[p].son[t];
		}
		t_[p].end = true;
	}
	int Find(int x) {
		int res = 0, p = 0;
		pre(i, 31, 0) {
			int t = GetBit(x, i);
			if (t_[p].son[t ^ 1] == -1)
				p = t_[p].son[t];
			else {
				p = t_[p].son[t ^ 1];
				res += Bin(i);
			}
		}
		return res;
	}
	int Max() {
		int res = 0;
		rep(i, 1, n) {
			res = max(res, Find(a[i]));
		}
		return res;
	}
} T;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) {
		cin >> a[i];
		T.Insert(a[i]);
	}
	cout << T.Max();
	return 0;
}
