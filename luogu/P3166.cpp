//[CQOI2014] ��������
//#define LOCAL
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
ll Cn3(ll x) { return x * (x - 1) * (x - 2) / 6; }
template<typename Tp> Tp Gcd(Tp a, Tp b) { return b ? Gcd(b, a % b) : a; }
ll ans, res;
ll n, m;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	ans = Cn3((n + 1) * (m + 1)) - (n + 1) * Cn3(m + 1) - (m + 1) * Cn3(n + 1);
	rep(i, 1, n) {
		rep(j, 1, m) {
			res += (n - i + 1) * (m - j + 1) * (Gcd(i, j) - 1);
		}
	}
	cout << ans - res * 2;
	return 0;
}