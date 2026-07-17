//�ŷ�����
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
ll d[30];
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	d[1] = 0, d[2] = 1, d[3] = 2;
	for (int i = 4; i < 30; ++i)
		d[i] = (i - 1) * (d[i - 1] + d[i - 2]);
	int n;
	cin >> n;
	cout << d[n];
	return 0;
}