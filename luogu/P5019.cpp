//[NOIP 2018 提高组] 铺设道路
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
const int N = 1e5 + 10;
int n;
int a[N];
int ans;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n)
	cin >> a[i];
	rep(i, 1, n)
	ans += max(0, a[i] - a[i - 1]);
	cout << ans;
	return 0;
}
