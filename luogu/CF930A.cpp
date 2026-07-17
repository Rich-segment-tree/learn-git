//Peculiar apple-tree
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 100010;
int n;
int fa[N];
int depth[N];//深度
int cnt[N];//cnt[i]:有多少个点深度为i
int ans;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	cnt[1] = 1, depth[1] = 1;
	for (int i = 2; i <= n; ++i) {
		cin >> fa[i];
		depth[i] = depth[fa[i]] + 1;
		cnt[depth[i]]++;
	}
	for (int i = 1; i <= n; i++)
		ans += (cnt[i] & 1);
	cout << ans;
	return 0;
}
