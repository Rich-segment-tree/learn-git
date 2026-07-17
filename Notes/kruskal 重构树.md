# kruskal 重构树

## [P8207 [THUPC 2022 初赛] 最小公倍树](https://www.luogu.com.cn/problem/P8207)

已知 $\operatorname{lcm}(a, b) = \frac{ab}{\gcd(a, b)}$。

那我们枚举 gcd，那么 $[L, R]$ 里的数都满足 $k\gcd \quad (k + 1)\gcd \cdots$。那么 $(k + 1)\gcd$ 以及往后，与 $k \gcd$ 连边才是最优的。

所以建边数量大概是 $\left\lfloor \frac{R - L}{1} \right\rfloor + \left\lfloor \frac{R - L}{2} \right\rfloor + \left\lfloor \frac{R - L}{3} \right\rfloor + \cdots$ 大概是 $(R - L) \log (R - L)$

因为 $\sum_{i = 1}^{n} \left\lfloor \frac{n}{i} \right\rfloor \approx n \ln n$。

完成，双 $\log$。

## [P4768 [NOI2018] 归程](https://www.luogu.com.cn/problem/P4768)

~~没有这道题就没有 kruskal 重构树~~

对于点 1 向其他点跑一遍最短路。

然后 kruskal 重构一颗最大生成树，新的点权就是边权。从叶子结点往根，点权单调下降。

从 v 往上跑，还要判断新的点权大于 p，可以用倍增往上走。

加入最后走到了 u 点，那么 u 的子树的叶子结点到 1 的距离取个 min 即可，这个可以在倍增 dfs 的时候统计一个子树上的最小 dis。

因为这个多的预处理，$\mathcal{O}(n \log n + q)$。