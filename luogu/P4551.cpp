//最长异或路径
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
#define Lowbit(x) ((x) & (-(x)))
#define Bin(i) (1 << (i))
#define SetBit(x, i) ((x) | Bin(i))
#define ClearBit(x, i) ((x) & (~ Bin(i)))
#define FlipBit(x, i) ((x) ^ Bin(i))
#define GetBit(x, i) (((x) >> (i)) & 1)
#define CheckAdjacent1(x) ((x) & ((x) >> 1))
const int N = 1e5 + 10;
template<typename Type_, const int num_point, const int num_edge, const int flag>
class ChainForwardStar {//链式前向星
  public:
	struct Edge {
		int v, nxt;//终点, 下一条边的编号
		Type_ w;//权值
	} e[num_edge * flag];
	int head[num_point], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { Mem(head, -1), idx = 0; }//清空图
	void AddEdge(int u, int v, Type_ w = 1) {//加边
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
ChainForwardStar<int, N, N, 2> C;
class Trie {
  private:
	struct Node {
		int son[2];
		Node() {
			son[1] = son[0] = -1;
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
	}
	int Find(int x) {
		int p = 0, res = 0;
		pre(i, 31, 0) {
			int t = GetBit(x, i);
			if (t_[p].son[t ^ 1] == -1)
				p = t_[p].son[t];
			else {
				res += Bin(i);
				p = t_[p].son[t ^ 1];
			}
		}
		return res;
	}
} T;
int w[N];
void Dfs(int f, int u, int ww) {
	T.Insert(ww);
	::w[u] = ww;
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		Dfs(u, v, ww ^ w);
	}
}
int n;
int ans;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n - 1) {
		int u, v, w;
		cin >> u >> v >> w;
		C.AddEdge(u, v, w);
		C.AddEdge(v, u, w);
	}
	Dfs(0, 1, 0);
	for (int i = 1; i <= n; ++i)
		ans = max(ans, T.Find(w[i]));
	cout << ans;
	return 0;
}
