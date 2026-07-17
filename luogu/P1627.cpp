//[CQOI2009] ÖÐÎ»Êý
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a,b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 1e5 + 10;
int n, b, a[N], sum[N];
int pos;
int ans;
map<int, vector<int> > mp;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> b;
	rep(i, 1, n) {
		cin >> a[i];
		if (a[i] == b) pos = i, a[i] = 0;
		else if (a[i] > b) a[i] = 1;
		else if (a[i] < b) a[i] = -1;
		sum[i] = sum[i - 1] + a[i];
	}
	rep(i, 0, n) {
		if (i >= pos) {
			for (auto j : mp[sum[i]]) {
				if ((i - j) & 1) {
					++ans;
					//	cout << j + 1 << ' ' << i << '\n';
				}
			}
		}
		else mp[sum[i]].push_back(i);
	}
	cout << ans;
	return 0;
}
