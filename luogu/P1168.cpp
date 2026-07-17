//中位数
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
const int MAXN = 1e5 + 10;
int n, a[MAXN];
std::priority_queue<int, std::vector<int>, std::less<int> > q1; // 大
std::priority_queue<int, std::vector<int>, std::greater<int> > q2; // 小
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int x;
	cin >> n >> x;
	q1.push(x); cout << x << '\n';
	rep(i, 2, n) {
		cin >> x;
		if (x <= q1.top()) q1.push(x);
		else q2.push(x);
		if (i % 2 == 1) {
			while (abs(int(q1.size() - q2.size())) > 1) {
				if (q1.size() > q2.size()) {
					q2.push(q1.top());
					q1.pop();
				}
				else {
					q1.push(q2.top());
					q2.pop();
				}
			}
			cout << (q1.size() > q2.size() ? q1.top() : q2.top()) << '\n';
		}
	}
	return 0;
}