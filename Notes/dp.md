[TOC]

# dp

## [P5924 [IOI 2004] Phidias 菲迪亚斯神](https://www.luogu.com.cn/problem/P5924)

水题，维护 dp[w] [h]  转移即可.

## [P14006 「florr IO Round 1」命运游戏](https://www.luogu.com.cn/problem/P14006)

发现距离单调不降 每一次会减少 0 1 2 $dp_{i, dis} = dp_{i - 1, dis} + dp_{i - 1, dis + 1} + dp_{i - 1, dis + 2}$。

最开始 $dp_{0, dis} = 1$

$ans = \sum\limits_{i = 1}^{dis} dp_{n, i}$

## [P15823 [JOI Open 2013] 观影 / Watching](https://www.luogu.com.cn/problem/P15823)

看到最小化 $w$，就可以开始想，$\ge w$ 都行，于是二分答案。

转化为了，对于给定的 $w$ 能不能用 $P$ 个长 $w$ 的块和 $Q$ 个长 $2w$ 的块覆盖完每一个 $A_i$。

这就可以考虑 dp 了。

如果把状态设计成 bool dp[i] [a] [b] 会 MLE。

那就 dp[i] [a] = b 表示前 i 个用 a 个小的最少用 b 个大的。

然后在 dp[n] [a(a <= p)] 中的最小 <= q

## [P14294 [JOI2024 预选赛 R2] 白色灯 2 / White Light 2](https://www.luogu.com.cn/problem/P14294)

[题解：P14294 [JOI2024 预选赛 R2] 白色灯 2 / White Light 2 - 洛谷专栏](https://www.luogu.com.cn/article/xzmh66al)

```cpp
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 2e5 + 5;
int n, a, b, c;
char s[MAXN];
ll dp[MAXN][4];
int Get(char ch) {
    if (ch == 'R') return 1;
    else if (ch == 'G') return 2;
    else if (ch == 'B') return 3;
    else return 0;
}
ll ans;
void Min(ll &x, ll y) { if (x > y) x = y; }
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> (s + 1) >> a >> b >> c;
    ans = (ll)n * std::min(a, b);
    memset(dp, 0x3f, sizeof dp);
    dp[0][0] = 0;
    for (int i = 1; i <= n; ++i) {
        Min(dp[i][0], dp[i - 1][0] + a);
        Min(dp[i][1], std::min(dp[i - 1][0], dp[i - 1][3]) + c * (s[i] != 'R'));
        Min(dp[i][2], dp[i - 1][1] + c * (s[i] != 'G'));
        Min(dp[i][3], dp[i - 1][2] + c * (s[i] != 'B'));
        ans = std::min(ans, std::min(dp[i][0], dp[i][3]) + (ll)(n - i) * b);
    }
    cout << ans;
    return 0;
}
```

# 概率 dp

## [P15569 [COCI 2025/2026 #5] 结构 / Struktura](https://www.luogu.com.cn/problem/P15569)

很明显分母是 $k^n$。分子考虑 dp

$|a_i - (n - i + 1)| \le 1$ 把整个数组翻转得到 $|a_i - i| \le 1$

- 如果 $a_i == i - 1$ 发现 $a_{i - 1}$ 不能取 $i - 2$ 否则以此类推 $a_n$ 就不行了；所以只能取 $i$。这两位固定了，那么 $dp_i += dp_{i - 2}$；
- 如果 $a_i == i$ $dp_i += dp_{i - 1}$
- 如果 $a_i == i + 1$ 发现 $a_{i + 1}$ 只能填 $i$。那么这个情况在算 $dp_{i + 1}$ 的时候就算着了。

$dp_i = dp_{i - 1} + dp_{i - 2}$ 矩阵快速幂即可。