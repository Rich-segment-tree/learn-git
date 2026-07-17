#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
#define Mem(a, b) memset(a, b, sizeof a)

const int MAXN = 1e5 + 10;
int n;
char s1[MAXN], s2[MAXN];
char t1[MAXN], t2[MAXN];
int cnt10[MAXN], cnt11[MAXN];
int cnt20[MAXN], cnt21[MAXN];
int zu1[MAXN], zu2[MAXN];
void Solve() {
	cin >> n;
	Mem(s1, 0), Mem(s2, 0);
	Mem(t1, 0), Mem(t2, 0);
	Mem(cnt10, 0); Mem(cnt11, 0);
	Mem(cnt20, 0); Mem(cnt21, 0);
	Mem(zu1, 0); Mem(zu2, 0);
	for (int i = 1; i <= n; ++i) cin >> s1[i];
	for (int i = 1; i <= n; ++i) cin >> s2[i];
	for (int i = 1; i <= n; ++i) cin >> t1[i];
	for (int i = 1; i <= n; ++i) cin >> t2[i];
	zu1[1] = zu2[1] = 1;
	if (s1[1] == '1') ++cnt11[zu1[1]];
	else ++cnt10[zu1[1]];
	if (s2[1] == '1') ++cnt21[zu2[1]];
	else ++cnt20[zu2[1]];
	for (int i = 2; i <= n; ++i) {
		if (t1[i] == '1' && t1[i - 1] == '1') zu1[i] = zu1[i - 1];
		else zu1[i] = i;
		if (s1[i] == '1') ++cnt11[zu1[i]];
		else ++cnt10[zu1[i]];
	}
	for (int i = 2; i <= n; ++i) {
		if (t2[i] == '1' && t2[i - 1] == '1') zu2[i] = zu2[i - 1];
		else zu2[i] = i;
		if (s2[i] == '1') ++cnt21[zu2[i]];
		else ++cnt20[zu2[i]];
	}
	int ans = 0;
	for (int i = 1; i <= n; ++i) {
		if (cnt10[zu1[i]] && cnt20[zu2[i]]) ++ans, --cnt10[zu1[i]], --cnt20[zu2[i]];
		else if (cnt11[zu1[i]] && cnt21[zu2[i]]) ++ans, --cnt11[zu1[i]], --cnt21[zu2[i]];
		else if (cnt10[zu1[i]]) --cnt10[zu1[i]], --cnt21[zu2[i]];
		else if (cnt11[zu1[i]]) --cnt11[zu1[i]], --cnt20[zu2[i]];
	}
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	while (t--) Solve();
	return 0;
}
