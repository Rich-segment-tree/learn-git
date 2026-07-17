[TOC]

# SegmentTree 基本

## [P3870 [TJOI2009] 开关](https://www.luogu.com.cn/problem/P3870)

太 easy 了，会区间反转即可，最后统计一个区间和。

## [P1253 扶苏的问题](https://www.luogu.com.cn/problem/P1253)

都做了 P2572 还不会这题？只不过区间覆盖会盖掉加法 tag 而已啦 qwq

## [P1558 色板游戏](https://www.luogu.com.cn/problem/P1558)

~~有没有听过 bitset 的大名？？？~~

每一个节点开一个 `bitset<31>` 也占不了多少空间，看一下，$\dfrac{4 \times10 ^ 5 \times 31}{8 \times 1024 \times 1024}$ 还没 10MB ，~~`bitset<31>` 还没 `int` 大~~

然后直接左儿子 | 右儿子，统计颜色数直接用 `bitset.count()` 。

## [P4588 [TJOI2018] 数学计算](https://www.luogu.com.cn/problem/P4588)

看到没，保证第 $pos$ 次操作一定为类型 1，对于每一个类型 1 的操作至多会被除一次

那我们先 build 一个叶子结点全是 1 的线段树，操作 1 就直接单点修改呗，操作 2 就把第 $pos$ 次操作的那个节点变回 1 ，对于每个节点维护区间积 $\bmod M$ 就可以了。~~都是绿题为啥这道这么简单。~~

## [P6492 [COCI 2010/2011 #6] STEP](https://www.luogu.com.cn/problem/P6492)

这下还要记录区间最左边和最右边的值才能判断能不能合并，~~有点烦~~ 。

```cpp
struct Node {
    int lval, rval, lmax, rmax, maxn, len;
    Node operator + (const Node &b) const {
        node res;
        res.lval = lval, res.rval = b.rval;
        res.lmax = lmax, res.rmax = b.rmax;
        res.maxn = max(maxn, b.maxn); // 先如此
        res.len = len + b.len;
        if(rval != b.lval) { // 可以合并
            res.maxn = max(res.maxn, rmax + b.lmax);
            if(lmax == len) res.lmax += b.lmax;
            if(b.rmax == b.len) res.rmax += rmax;
        }
        return res;
    }
} t[N << 2];
```

## [P12539 [XJTUPC 2025] 结束乐队](https://www.luogu.com.cn/problem/P12539)

虽然放在基础这里实际上并不基础。

注意**排列**，这个是个很强的性质。

那么 $[l, r]$ 中的最小值转化为 $[1, l - 1]$ 与 $[r +1, n]$ 最小值中更小的那个。

# SegmentTree 进阶



## [P1438 无聊的数列](https://www.luogu.com.cn/problem/P1438)

令两个等差数列首项为 $k_1, k_2$ ，公差为 $d_1, d_2$ 且两个等差数列项数相等，那么两者相加后 $k' = k_1 + k_2, d' = d_1 + d_2$ ，手模一下发现显然。那么就证明了是可以合并的，可以用线段树做。

附一些公式（首项为 $k$ ，公差为 $d$ ）：

第 $n$ 项：$k + (n - 1)d$ ；前 $n$ 项和：$\dfrac{n[2k + (n - 1)d]}{2}$

PushUp 的时候好好写，然后打好 tag ，这题就完事了。

## [P2572 [SCOI2010] 序列操作](https://www.luogu.com.cn/problem/P2572)

~~太有意思了五种操作~~

要统计 1 的个数和最多的连续的 1 的个数。

前两种操作区间覆盖，很好写，打个 tag 即可。

第三种操作，区间取反，以及就是，0 和 1 的个数交换，最多的连续的 0 和 1 的个数也交换了，那么为了这个操作，我们不仅要统计 1 的个数和最多的连续的 1 的个数，还要统计 0 的这些信息。

剩下两个询问就不说了。

0 和 1 的个数简直是 ~~so easy~~ ，那么我们考虑如何维护最多的连续的 1 和 0 的个数：

```C++
struct Node {
    int len, sum[2], lmax[2], rmax[2], maxn[2];
    int cov_tag, xor_tag;
    Node() {
        len = sum[0] = sum[1] = lmax[0] = lmax[1] = rmax[0] = rmax[1] = maxn[0] = maxn[1] = 0;
        cov_tag = -1;
        xor_tag = 0;
    }
} t[N << 2];
```

很明显 `sum` 、 `lmax` 、 `rmax` 可以先维护起：

```C++
rep(i, 0, 1)
    res.sum[i] = sum[i] + b.sum[i],
    res.lmax[i] = lmax[i], res.rmax[i] = b.rmax[i];
```

万一左儿子全是 1 呢？那么 `res.lmax[1]` 也可以加上 `b.lmax[1]` 呀，可以扩展出去的（所以还要维护一个区间长度）：

```C++
rep(i, 0, 1) if(maxn[i] == len) res.lmax[i] += b.lmax[i];
rep(i, 0, 1) if(b.maxn[i] == b.len) res.rmax[i] += rmax[i];
```

又到了维护连续的 1 和 0 的时刻了：

```C++
rep(i, 0, 1) res.maxn[i] = max(maxn[i], b.maxn[i], rmax[i] + b.lmax[i]);
```

还有两种操作的代码，直接注释：

```C++
void Cov(int p, int c) {
    t[p].cov_tag = c;
    t[p].xor_tag = 0; // 覆盖掉反转 tag
    t[p].sum[c] = t[p].lmax[c] = t[p].rmax[c] = t[p].maxn[c] = t[p].len; // 覆盖后更新
    c ^= 1; // 另一个数字全是 0
    t[p].sum[c] = t[p].lmax[c] = t[p].rmax[c] = t[p].maxn[c] = 0;
}
void Xor(int p) {
    swap(t[p].sum[0], t[p].sum[1]); // 全部交换
    swap(t[p].lmax[0], t[p].lmax[1]);
    swap(t[p].rmax[0], t[p].rmax[1]);
    swap(t[p].maxn[0], t[p].maxn[1]);
    if(t[p].cov_tag != -1) t[p].cov_tag ^= 1; // 如果有覆盖 tag 那么把覆盖 tag 反转即可
    else t[p].xor_tag ^= 1;
}
void PushDown(int p, int l, int r) {
    if(t[p].cov_tag != -1) {
        Cov(ls, t[p].cov_tag);
        Cov(rs, t[p].cov_tag);
        t[p].cov_tag = -1; // 初始化成一个不可能，或是一个无效的数
    }
    if(t[p].xor_tag != 0) {
        Xor(ls);
        Xor(rs);
        t[p].xor_tag = 0;
    }
}
```

## [P1471 方差](https://www.luogu.com.cn/problem/P1471)

平均数好说啊，维护区间和即可。

推导一下方差怎么办：
$$
\begin{eqnarray}
s^2 & = & \frac{1}{n}\sum_{i  =  1}^n (a_i - \bar{a})^2\\ 
\therefore ns^2 & = & \sum_{i  =  1}^n (a_i^2 + \bar{a}^2 -2a_i\bar{a}) \\
& = & n\bar{a}^2 -2\bar{a}\sum_{i = 1}^{n} a_i + \sum_{i = 1}^{n} a_i^2 \\
\end{eqnarray}
$$
很明显，$\begin{eqnarray}
\sum_{i = 1}^n a_i = n\bar{a}
\end{eqnarray}$ ，那么将这个式子代入得：
$$
\begin{eqnarray}
ns^2 & = & \left( \sum_{i = 1}^{n} a_i^2 \right) - n\bar{a}^2 \\
\therefore s^2 & = & \frac{\sum\limits_{i = 1}^{n} a_i^2}{n} - \bar{a}^2
\end{eqnarray}
$$
就维护区间平方和就可以了。

## [P2824 [HEOI2016/TJOI2016] 排序](https://www.luogu.com.cn/problem/P2824)

很巧妙。

只有一次询问，且 $n$ 个整数是 $1$ 到 $n$ 的排列，那么，我们离线，二分答案 $mid$，将数组内所有大于等于 $ans$ 简化为 $1$，小于 $ans$ 的简化成 $0$。$0$ 和 $1$ 的排序，很明显，统计 $[l, r]$ 的 $1$ 的个数，如果升序则前面覆盖成 $0$，后面覆盖成 $1$。降序反过来。

最后统计第 $q$ 个位置上的答案，如果是 $1$ 说明排序后这里的数大于等于 $mid$，于是 $l = mid + 1$，否则 $r = mid - 1$。注意区间里没有 $1$ 的时候的边界判断。

主要是区间推平操作，可以用线段树维护：

```cpp
const int MAXN = 1e5 + 5, MAXM = MAXN;
int n, m, q;
int a[MAXN];
struct Oper {
    int opt, l, r;
} op[MAXM];
struct Seg {
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
    struct Node {
        int cnt1, cov;
        Node() { cnt1 = 0, cov = -1; }
        Node operator + (const Node &oth) const {
            Node res;
            res.cnt1 = this->cnt1 + oth.cnt1;
            return res;
        }
    } t[MAXN << 2];
    void Cov(int p, int l, int r, int v) {
        if (v == 0) t[p].cnt1 = 0;
        else t[p].cnt1 = r - l + 1;
        t[p].cov = v;
    }
    void PushDown(int p, int l, int r) {
        if (t[p].cov != -1) {
            Cov(lson, t[p].cov);
            Cov(rson, t[p].cov);
            t[p].cov = -1;
        }
    }
    void BuildTree(int p, int l, int r, int x) {
        if (l == r) {
            t[p].cnt1 = (a[l] >= x);
            return;
        }
        BuildTree(lson, x), BuildTree(rson, x);
        t[p] = t[ls] + t[rs];
    }
    void Modify(int p, int l, int r, int x, int y, int v) {
        if (x <= l && r <= y) {
            Cov(p, l, r, v);
            return;
        }
        PushDown(p, l, r);
        if (x <= mid) Modify(lson, x, y, v);
        if (y >  mid) Modify(rson, x, y, v);
        t[p] = t[ls] + t[rs];
    }
    int Query1(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return t[p].cnt1;
        PushDown(p, l, r);
        int res = 0;
        if (x <= mid) res += Query1(lson, x, y);
        if (y >  mid) res += Query1(rson, x, y);
        return res;
    }
#undef mid
} T;
bool Check(int x) {
    T.BuildTree(1, 1, n, x);
    rep (i, 1, m) {
        int opt = op[i].opt, l = op[i].l, r = op[i].r;
        int cnt1 = T.Query1(1, 1, n, l, r);
        if (opt == 0) {
            if (l <= r - cnt1) T.Modify(1, 1, n, l, r - cnt1, 0);
            if (r - cnt1 + 1 <= r) T.Modify(1, 1, n, r - cnt1 + 1, r, 1);
        }
        else {
            if (l <= l + cnt1 - 1) T.Modify(1, 1, n, l, l + cnt1 - 1, 1);
            if (l + cnt1 <= r) T.Modify(1, 1, n, l + cnt1, r, 0);
        }
    }
    return T.Query1(1, 1, n, q, q) == 1;
}
void Solve() {
    cin >> n >> m;
    rep (i, 1, n) cin >> a[i];
    rep (i, 1, m) cin >> op[i].opt >> op[i].l >> op[i].r;
    cin >> q;
    int l = 1, r = n, ans;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (Check(mid)) l = mid + 1, ans = mid;
        else r = mid - 1;
    }
    cout << ans;
}
```

## [P9049 [PA 2021] Mopadulo](https://www.luogu.com.cn/problem/P9049)

$dp_i$ 为从 $1$ 到 $i$ 所有满足条件的方案数

$dp_i = \sum\limits_{j = 0}^{i - 1} dp_j\ \ if((s_i - s_j) \equiv 0\pmod{2})$

暴力明显 $n^2$

我们再看 $s_i - s_j$。因为是模意义下，所以得看大小

如果 $s_i > s_j$ 并且 $(s_i - s_j) \equiv 0\pmod{2}$ 那么可以加上。

如果 $s_i < s_j$ 那么 $(s_i - s_j + 10^9 + 7) \equiv 0 \pmod{2}$ 即 $(s_i - s_j) \equiv 1 \pmod{2}$

我们用两个线段树维护 dp 那么就要分 $s_i$ 的奇偶。

先对 $s_i$ 离散化，因为我们只关心 $s_i$ 的相对大小和奇偶性。

加上比 $s_i$ 小的奇偶性相同的 dp 值，加上比 $s_i$ 大的奇偶性不同的 dp 值。最后再插入进去

```cpp
    std::sort(s2 + 1, s2 + n + 1);
    int len = std::unique(s2 + 1, s2 + n + 1) - s2 - 1;
    for (int i = 1; i <= n; ++i) {
        int p = std::lower_bound(s2 + 1, s2 + len + 1, s[i]) - s2;
        int p1 = std::upper_bound(s2 + 1, s2 + len + 1, s[i]) - s2;
        if (s[i] % 2 == 0) {
            dp[i] = 1;
            dp[i] += T1.Query(1, 1, len, 1, p) + T2.Query(1, 1, len, p1, len);
        }
        else {
            dp[i] += T1.Query(1, 1, len, p1, len) + T2.Query(1, 1, len, 1, p);
        }
        dp[i] %= mod;
        if (s[i] % 2 == 0) T1.Add(1, 1, len, p, dp[i]);
        else T2.Add(1, 1, len, p, dp[i]);
    }
    cout << dp[n] % mod;
```

## [P7492 [传智杯 #3 决赛] 序列](https://www.luogu.com.cn/problem/P7492)

观察到：一个数最多被或 30 次。

那么我们记一个 flag 为区间 &。那么 (flag & k) == k 说明这个区间不用再 | 了。

和区间开根号很像。

修改就判断(flag & k) == k和单点修改。

查询就很正常。

记得答案和 0 取 max

```cpp
// [传智杯 #3 决赛] 序列
#include <bits/stdc++.h>
using ll = long long;
using std::cin; using std::cout;
const int MAXN = 1e5 + 5;
const ll INF = 0x3f3f3f3f3f3f3f3fll;
int n, m;
int a[MAXN];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
    ll mxn, lmx, rmx, sum;
    ll flag;
    Node() : mxn(-INF), lmx(-INF), rmx(-INF), sum(0), flag(-1) {}
} t[MAXN << 2];
Node Merge (const Node &l, const Node &r) {
    Node res;
    res.sum = l.sum + r.sum;
    res.lmx = std::max(l.lmx, l.sum + r.lmx);
    res.rmx = std::max(l.rmx + r.sum, r.rmx);
    res.mxn = std::max({l.mxn, r.mxn, l.rmx + r.lmx});
    res.flag = l.flag & r.flag;
    return res;
}
void BuildTree(int p, int l, int r) {
    if (l == r) {
        t[p].lmx = t[p].rmx = t[p].mxn = t[p].sum = a[l];
        t[p].flag = a[l];
        return;
    }
    BuildTree(lson); BuildTree(rson);
    t[p] = Merge(t[ls], t[rs]);
}
void Modify(int p, int l, int r, int x, int y, int k) {
    if ((t[p].flag & k) == k) return; // 都有就不需要或了
    if (l == r) {
        ll tmp = t[p].sum | k;
        t[p].lmx = t[p].rmx = t[p].mxn = t[p].sum = tmp;
        t[p].flag = tmp;
        return;
    }
    if (x <= mid) Modify(lson, x, y, k);
    if (y > mid) Modify(rson, x, y, k);
    t[p] = Merge(t[ls], t[rs]);
}
Node Query(int p, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[p];
    if (y <= mid) return Query(lson, x, y);
    if (x > mid) return Query(rson, x, y);
    return Merge(Query(lson, x, y), Query(rson, x, y));
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    BuildTree(1, 1, n);
    while (m--) {
        int op, l, r, k;
        cin >> op >> l >> r;
        if (op == 1) {
            cout << std::max(0ll, Query(1, 1, n, l, r).mxn) << '\n';
        }
        else {
            cin >> k;
            Modify(1, 1, n, l, r, k);
        }
    }
    return 0;
}
```

## [P1712 [NOI2016] 区间](https://www.luogu.com.cn/problem/P1712)

因为我们关心序列的长度和左右端点，不关心它的 id。我们希望选中的 $m$ 个区间的区间长的极差最小，所以区间按长度从小到大排序。

然后双指针 i , j 遍历区间：

先把 $seg_i$ 加入，统计是否有个点被包含至少 $m$ 次。

while 有，就把 $seg_i - seg_j$ 计入答案，并删去 $seg_j$。

如何统计一个点被包含几次呢？可以离散化 + SegmentTree。

## [P6688 可重集](https://www.luogu.com.cn/problem/P6688)

可以使用哈希

设 $hash(l, r) = \sum\limits_{i = l}^r base^{a_i}$。那么 $hash(l1, r1) \cdot base^k = hash(l2, r2)$。

$k$ 怎么求呢？可以用最小值的差。

可以双哈希 + 随机底数+ 取模

## [P4113 [HEOI2012] 采花](https://www.luogu.com.cn/problem/P4113)

与 HH 的项链极其相像，但是 1 要打在 lst1 上，-1 要减在 lst2 上

```cpp
if (lst2[x[i]]) {
    T.Modify(1, 1, n, lst2[x[i]], -1);
    T.Modify(1, 1, n, lst1[x[i]], 1);
    lst2[x[i]] = lst1[x[i]];
    lst1[x[i]] = i;
}
else if (lst1[x[i]]) {
    T.Modify(1, 1, n, lst1[x[i]], 1);
    lst2[x[i]] = lst1[x[i]];
    lst1[x[i]] = i;
}
else {
    lst1[x[i]] = i;
}
for (auto que : ask[i]) {
    ans[que.id] = T.Query(1, 1, n, que.l, i);
}
```

## [P6186 [NOI Online #1 提高组] 冒泡排序](https://www.luogu.com.cn/problem/P6186)

如果  $a_i$ 前面有 $b_i$ 个比他大的数，那么冒泡 $k$ 次后剩 $\max(b_i - k, 0)$。

那么对于 $b_i$ 值域线段树，每次要求 $\ge k$ 的 $b_i$ 的 $\sum b_i - k$，需要维护 b_i * 个数 和 个数。

query 写完了，说说 modify

先说 $a_x < a_{x + 1}$ 的情况：

那么交换后 $b_x$ 会++。在线段树上删去 $b_x$ 加上 $b_x + 1$。然后交换 $a, b$ 便于下次比较。

$a_x > a_{x + 1}$ 同理。

一定要是 **else if**  否则会交换两次！

```cpp
    if (a[x] < a[x + 1]) {
        T.Modify(1, 0, n, b[x], -1);
        T.Modify(1, 0, n, b[x] + 1, 1);
        b[x]++;
        std::swap(a[x], a[x + 1]);
        std::swap(b[x], b[x + 1]);
    }
    else if (a[x] > a[x + 1]) {
        T.Modify(1, 0, n, b[x + 1], -1);
        T.Modify(1, 0, n, b[x + 1] - 1, 1);
        b[x + 1]--;
        std::swap(a[x], a[x + 1]);
        std::swap(b[x], b[x + 1]);
    }
```

## [P6157 有趣的游戏](https://www.luogu.com.cn/problem/P6157)

$w_x \text{mod} w_y$ 那么我们当然想要 $w_y$ 尽量大，同时 $w_x$ 在严格小于 $w_y$ 的情况下尽量大。感性得可以说，$w_x$ 就是严格次大值，$w_y$ 就是最大值。

证明一下：当前的答案就是严格次大值。那么如果想要更大就需要全局最大值作为被模数，但很明显，此时最大的模数是严格次大值，取模后就小于严格次大值了，所以不行。

所以说我们要先树剖 + 维护区间严格次大值和最大值的 sgt。

对于 B，那就记录最大值和次大值的位置，然后删去，再 Query，再补回来，再输出。

# 扫描线

## [P5490 【模板】扫描线 & 矩形面积并](https://www.luogu.com.cn/problem/P5490)

```C++
//【模板】扫描线 & 矩形面积并
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
// #define int ll
const int N = 1e5 + 10;
struct Line { // 每根竖线
    int x, y1, y2, k;
    bool operator < (const Line &b) const {
        return x < b.x;
    }
} l[N << 1]; // 一个矩形两根竖线
int y[N << 1]; // 一个矩形一个上界一个下界
int cntl, cnty; // 计数器
class SegmentTree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
    struct Node {
        ll len;
        int mark; // 标记这个区间现在有没有被矩形完全包含
        Node(): len(0), mark(0) {}
    } t[N << 4]; // 本来两根竖线就应该乘 2 ，线段树本身又要 4 倍空间，但 PushUp 中叶节点要访问一次左右儿子，所以开 16 倍
    void PushUp(int p, int l, int r) {
        if(t[p].mark) t[p].len = y[r + 1] - y[l]; // 第 i 个区间是 [y[l], y[l + 1) 左闭右开
        else t[p].len = t[ls].len + t[rs].len; // 这里因为没有判断叶节点所以开 16 倍空间
    }
  public:
    void Modify(int p, int l, int r, int x, int y, int v) {
        if(x <= l && r <= y) {
            t[p].mark += v; // 打标记
            PushUp(p, l, r);
            return;
        }
        if(x <= mid) Modify(lson, x, y, v);
        if(y > mid) Modify(rson, x, y, v);
        PushUp(p, l, r);
    }
    ll Query() { return t[1].len; }
} T;
int Rank(int x) { // 离散化模板
    return std::lower_bound(y + 1, y + cnty + 1, x) - y;
}
int n;
ll ans; // 十年 OI 一场空，不开 long long 见祖宗！！！！
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0), std::cout.tie(0);
    cin >> n;
    rep(i, 1, n) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        l[++cntl] = {x1, y1, y2, 1};
        l[++cntl] = {x2, y1, y2, -1};
        y[++cnty] = y1;
        y[++cnty] = y2;
    }
    sort(l + 1, l + cntl + 1);
    sort(y + 1, y + cnty + 1);
    cnty = unique(y + 1, y + cnty + 1) - y - 1; // 要去重
    rep(i, 1, cntl - 1) { // Rank(l[i].y2) 表示下一个区间的序号，所以要 - 1 （左闭右开区间）
        T.Modify(1, 1, cnty, Rank(l[i].y1), Rank(l[i].y2) - 1, l[i].k);
        ans += 1ll * (l[i + 1].x - l[i].x) * T.Query(); // 统计答案
    }
    cout << ans;
    return 0;
}
```

## [P1502 窗口的星星](https://www.luogu.com.cn/problem/P1502)

边框上的星星不算，那么我们不妨将边框长宽都减小 0.5 ，那么边界的坐标都要 -1 

如果星星的坐标是 $(x, y)$ ，那么窗户右上角端点坐标出现在 $(x \to x + w - 1, y \to y + h - 1)$ ，这些点可以构成一个矩形，给这个矩形一个权值，就是星星的亮度。那么右上角端点在两个矩形交集的窗户可以同时框住两个星星。

此时我们可以将问题转化为：平面上有若干个矩形，每个矩形都带有一个权值，求在哪个坐标上权值的总和最大。

扫描线！！！

### 坑点：

- 扫描线的小于号，不仅要按照 x (或 y ) 排。如果此处刚好一个矩形结束，另一个矩形开始呢？因为已经经过如上处理，所以即使是在边界上也能看到星星。所以啊，除了按照 x (或 y ) 排，还要按照星星亮度从大到小排序。
- 注意题目中星星的坐标： $0 \le x_i,y_i < 2^{31}$ 如果星星坐标是一个：`2147483647 2147483647` （数据没有浮木），我问你，算矩形时 + w - 1，+ h - 1 ，`int` 会不会炸？~~十年 OI 一场空，不开 long long 见祖宗~~。并且有非常多的地方要改成 long long ，~~劝你`#define int long long`~~

```C++
//窗口的星星
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define int ll
const int MAXN = 1e4 + 10;
int t, n, w, h;
struct Line {
    ll x1, y1, y2, k;
    bool operator < (const Line &b) const {
        if(x1 == b.x1) return k > b.k; // 处理矩形刚好相邻的情况
        return x1 < b.x1;
    }
} l[MAXN << 1];
ll cntl, cnty, y[MAXN << 1];
ll ans;
class SegmentTree { // 区间加，求最大值的线段树
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
    struct Node {
        ll maxn, add_tag;
        Node(): maxn(0), add_tag(0) {}
        Node operator + (const Node &b) const {
            Node res;
            res.add_tag = 0;
            res.maxn = max(maxn, b.maxn);
            return res;
        }
    } t[MAXN << 5];
    void Add(int p, ll v) {
        t[p].add_tag += v;
        t[p].maxn += v;
    }
    void PushDown(int p) {
        if(t[p].add_tag != 0) {
            Add(ls, t[p].add_tag);
            Add(rs, t[p].add_tag);
            t[p].add_tag = 0;
        }
    }
  public:
    void Clear() { Mem(t, 0); }
    void Modify(int p, int l, int r, int x, int y, ll v) {
        if(x <= l && r <= y) {
            Add(p, v);
            return;
        }
        PushDown(p);
        if(x <= mid) Modify(lson, x, y, v);
        if(y > mid) Modify(rson, x, y, v);
        t[p] = t[ls] + t[rs];
    }
    ll Query() { return t[1].maxn; }
} T;
int Rank(int x) { // 离散化
    return std::lower_bound(y + 1, y + cnty + 1, x) - y;
}
void Init() { // 多测不清空，亲人两行泪
    T.Clear();
    Mem(l, 0), Mem(y, 0);
    cntl = cnty = ans = 0;
}
signed main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0), std::cout.tie(0);
    cin >> t;
    while(t--) {
        Init();
        cin >> n >> w >> h;
        rep(i, 1, n) {
            int a, b, c;
            cin >> a >> b >> c;
            l[++cntl] = {a, b, b + h - 1, c};
            l[++cntl] = {a + w - 1, b, b + h - 1, -c};
            y[++cnty] = b;
            y[++cnty] = b + h - 1;
        }
        sort(l + 1, l + cntl + 1);
        sort(y + 1, y + cnty + 1);
        cnty = unique(y + 1, y + cnty + 1) - y - 1; // 离散化
        rep(i, 1, cntl - 1) { 
            T.Modify(1, 1, cnty, Rank(l[i].y1), Rank(l[i].y2), l[i].k);// 这个地方不需要 -1 是因为在边界也可以看到星星，是闭区间，并且不需要乘 x 
            ans = max(ans, T.Query());
        }
        cout << ans << '\n';
    }
    return 0;
}
```

## [P11833 [省选联考 2025] 推箱子](https://www.luogu.com.cn/problem/P11833)

首先按时间排序，很明显应该先搞时间紧的。

考虑往右推的情况。

设当前位置为 $p_i$，那么，如果 $i$ 箱子要挪到 $b_i$ 上，成为途中需要挪动的箱子的充要条件是 $b_i + (j - i) \le p_j$（目标位置 + 箱子数 <= j的位置）。就是 $p_j - j \ge b_i - i$。

那么对于线段树，就要维护 $p_i - i$。挪动箱子后，箱子会从 $b_i$ 向右连续排列，那么 $p_j - j$ 是个定值，可以区间覆盖做。细节挺多，注意实现。

# 吉司机线段树

主要解决区间历史最值和区间最值操作，均摊 $O(n \log^2 n)$。

## [P6242 【模板】线段树 3（区间最值操作、区间历史最值）](https://www.luogu.com.cn/problem/P6242)

如果只有 1 3 4 操作就非常简单。我们考虑一下 2 5

把区间里的数分组：最大值和其他值。

区间加没啥，区间取 min 就最大值 >= v 次大值 <= v 的区间，修改最大值。

我们记 `val 最大值加的数 valh 历史最大值加的数 nval 非最大值加的数 nvalh 历史非最大值加的数`，那么区间加就是 (k, k ,k, k)，对于最大值 >= v 次大值 <= v 的区间是 (v - mx, v - mx, 0, 0)

那么很容易写出 pushup，单点加：

```cpp
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
    // info
    ll sum, mx, mx2, mxh; // 和、最大值、严格次大值，历史最大值
    ll nummx; // 最大值个数
    // tag
    ll mxadd, mxaddh; // 最大值加法 tag, 历史最大值加法 tag
    ll nmxadd, nmxaddh; // 非最大值加法 tag, 非历史最大值加法 tag
} t[MAXN << 2];
void PushUp(int p) {
    t[p].sum = t[ls].sum + t[rs].sum;
    t[p].mx = max(t[ls].mx, t[rs].mx);
    t[p].mxh = max(t[ls].mxh, t[rs].mxh);

    if (t[ls].mx == t[rs].mx) {
        t[p].nummx = t[ls].nummx + t[rs].nummx;
        t[p].mx2 = max(t[ls].mx2, t[rs].mx2);
    }
    else if (t[ls].mx > t[rs].mx) {
        t[p].nummx = t[ls].nummx;
        t[p].mx2 = max(t[ls].mx2, t[rs].mx);
    }
    else if (t[ls].mx < t[rs].mx) {
        t[p].nummx = t[rs].nummx;
        t[p].mx2 = max(t[rs].mx2, t[ls].mx);
    }
}
/* val 最大值加的数 valh 历史最大值加的数 nval 非最大值加的数 nvalh 历史非最大值加的数 */
void ApplyAdd(int p, int l, int r, ll val, ll valh, ll nval, ll nvalh) {
    t[p].mxh = max(t[p].mxh, t[p].mx + valh); // 先处理历史最值，因为后面会修改
    t[p].sum += t[p].nummx * val + (r - l + 1 - t[p].nummx) * nval;
    t[p].mx += val;
    if (t[p].mx2 != -INF) t[p].mx2 += nval;

    t[p].mxaddh = max(t[p].mxaddh, t[p].mxadd + valh);
    t[p].nmxaddh = max(t[p].nmxaddh, t[p].nmxadd + nvalh);
    t[p].mxadd += val;
    t[p].nmxadd += nval;
}
```

pushdown 就是如果你有最大值就传给你，否则就传非最大值的

```cpp
void PushDown(int p, int l, int r) {
    int maxn = max(t[ls].mx, t[rs].mx);
    if (t[ls].mx == maxn) ApplyAdd(lson, t[p].mxadd, t[p].mxaddh, t[p].nmxadd, t[p].nmxaddh);
    else ApplyAdd(lson, t[p].nmxadd, t[p].nmxaddh, t[p].nmxadd, t[p].nmxaddh);

    if (t[rs].mx == maxn) ApplyAdd(rson, t[p].mxadd, t[p].mxaddh, t[p].nmxadd, t[p].nmxaddh);
    else ApplyAdd(rson, t[p].nmxadd, t[p].nmxaddh, t[p].nmxadd, t[p].nmxaddh);

    t[p].mxadd = t[p].mxaddh = t[p].nmxadd = t[p].nmxaddh = 0;
}
```

建树，区间加，查询都很简单，就是区间取 min 要修改

```cpp
void ModifyMin(int p, int l, int r, int x, int y, ll v) {
    if (t[p].mx <= v) return; // 所有值都 <= v 操作无意义
    if (x <= l && r <= y && t[p].mx2 <= v) {
        ApplyAdd(p, l, r, v - t[p].mx, v - t[p].mx, 0, 0); // 对最大值 >= v 次大值 <= v 的区间操作
        return;
    }
    PushDown(p, l, r);
    if (x <= mid) ModifyMin(lson, x, y, v);
    if (y >  mid) ModifyMin(rson, x, y, v);
    PushUp(p);
}
```

然后就完成了：

```cpp
// 【模板】线段树 3（区间最值操作、区间历史最值）
#include <bits/stdc++.h>
using std::cin; using std::cout; using std::max;
using ll = long long;

const int MAXN = 5e5 + 10;
const ll INF = 0x3f3f3f3f3f3f3f3fll;
int n, m, a[MAXN];
class SegmentTree {
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
    struct Node {
        // info
        ll sum, mx, mx2, mxh; // 和、最大值、严格次大值，历史最大值
        ll nummx; // 最大值个数
        // tag
        ll mxadd, mxaddh; // 最大值加法 tag, 历史最大值加法 tag
        ll nmxadd, nmxaddh; // 非最大值加法 tag, 非历史最大值加法 tag
    } t[MAXN << 2];
    void PushUp(int p) {
        t[p].sum = t[ls].sum + t[rs].sum;
        t[p].mx = max(t[ls].mx, t[rs].mx);
        t[p].mxh = max(t[ls].mxh, t[rs].mxh);

        if (t[ls].mx == t[rs].mx) {
            t[p].nummx = t[ls].nummx + t[rs].nummx;
            t[p].mx2 = max(t[ls].mx2, t[rs].mx2);
        }
        else if (t[ls].mx > t[rs].mx) {
            t[p].nummx = t[ls].nummx;
            t[p].mx2 = max(t[ls].mx2, t[rs].mx);
        }
        else if (t[ls].mx < t[rs].mx) {
            t[p].nummx = t[rs].nummx;
            t[p].mx2 = max(t[rs].mx2, t[ls].mx);
        }
    }
    /* val 最大值加的数 valh 历史最大值加的数 nval 非最大值加的数 nvalh 历史非最大值加的数 */
    void ApplyAdd(int p, int l, int r, ll val, ll valh, ll nval, ll nvalh) {
        t[p].mxh = max(t[p].mxh, t[p].mx + valh);
        t[p].sum += t[p].nummx * val + (r - l + 1 - t[p].nummx) * nval;
        t[p].mx += val;
        if (t[p].mx2 != -INF) t[p].mx2 += nval;

        t[p].mxaddh = max(t[p].mxaddh, t[p].mxadd + valh);
        t[p].nmxaddh = max(t[p].nmxaddh, t[p].nmxadd + nvalh);
        t[p].mxadd += val;
        t[p].nmxadd += nval;
    }
    void PushDown(int p, int l, int r) {
        int maxn = max(t[ls].mx, t[rs].mx);

        if (t[ls].mx == maxn) ApplyAdd(lson, t[p].mxadd, t[p].mxaddh, t[p].nmxadd, t[p].nmxaddh);
        else ApplyAdd(lson, t[p].nmxadd, t[p].nmxaddh, t[p].nmxadd, t[p].nmxaddh);

        if (t[rs].mx == maxn) ApplyAdd(rson, t[p].mxadd, t[p].mxaddh, t[p].nmxadd, t[p].nmxaddh);
        else ApplyAdd(rson, t[p].nmxadd, t[p].nmxaddh, t[p].nmxadd, t[p].nmxaddh);

        t[p].mxadd = t[p].mxaddh = t[p].nmxadd = t[p].nmxaddh = 0;
    }
public:
    void BuildTree(int p, int l, int r) {
        if (l == r) {
            t[p].sum = t[p].mx = t[p].mxh = a[l];
            t[p].nummx = 1;
            t[p].mx2 = -INF;
            t[p].mxadd = t[p].mxaddh = t[p].nmxadd = t[p].nmxaddh = 0;
            return;
        }
        BuildTree(lson), BuildTree(rson);
        PushUp(p);
    }
    void ModifyAdd(int p, int l, int r, int x, int y, ll k) {
        if (x <= l && r <= y) {
            ApplyAdd(p, l, r, k, k, k, k);
            return;
        }
        PushDown(p, l, r);
        if (x <= mid) ModifyAdd(lson, x, y, k);
        if (y >  mid) ModifyAdd(rson, x, y, k);
        PushUp(p);
    }
    void ModifyMin(int p, int l, int r, int x, int y, ll v) {
        if (t[p].mx <= v) return;
        if (x <= l && r <= y && t[p].mx2 <= v) {
            ApplyAdd(p, l, r, v - t[p].mx, v - t[p].mx, 0, 0);
            return;
        }
        PushDown(p, l, r);
        if (x <= mid) ModifyMin(lson, x, y, v);
        if (y >  mid) ModifyMin(rson, x, y, v);
        PushUp(p);
    }
    ll QuerySum(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return t[p].sum;
        PushDown(p, l, r);
        if (y <= mid) return QuerySum(lson, x, y);
        if (x >  mid) return QuerySum(rson, x, y);
        return QuerySum(lson, x, y) + QuerySum(rson, x, y);
    }
    ll QueryMax(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return t[p].mx;
        PushDown(p, l, r);
        if (y <= mid) return QueryMax(lson, x, y);
        if (x >  mid) return QueryMax(rson, x, y);
        return max(QueryMax(lson, x, y), QueryMax(rson, x, y));
    }
    ll QueryMaxh(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return t[p].mxh;
        PushDown(p, l, r);
        if (y <= mid) return QueryMaxh(lson, x, y);
        if (x >  mid) return QueryMaxh(rson, x, y);
        return max(QueryMaxh(lson, x, y), QueryMaxh(rson, x, y));
    }
} T;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    T.BuildTree(1, 1, n);
    while (m--) {
        int op, l, r, x; cin >> op >> l >> r;
        if (op == 1) {
            cin >> x;
            T.ModifyAdd(1, 1, n, l, r, x);
        }
        if (op == 2) {
            cin >> x;
            T.ModifyMin(1, 1, n, l, r, x);
        }
        if (op == 3) cout << T.QuerySum(1, 1, n, l, r) << '\n';
        if (op == 4) cout << T.QueryMax(1, 1, n, l, r) << '\n';
        if (op == 5) cout << T.QueryMaxh(1, 1, n, l, r) << '\n';
    }
    return 0;
}
```

## [P4314 CPU 监控](https://www.luogu.com.cn/problem/P4314)

区间最值，区间历史最值，区间加，区间覆盖。

区间加如果在区间覆盖后面，相当于覆盖一次原来的值 + v

所以只剩加法和一堆覆盖，先加后覆盖即可

```cpp
// CPU 监控
#include <bits/stdc++.h>
using std::cin; using std::cout; using std::max;

const int MAXN = 1e5 + 10, inf = INT_MAX;
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
    int mx, mxh;
    int add, addh, cov, covh;
} t[MAXN << 2];
void PushUp(int p) {
    t[p].mx = max(t[ls].mx, t[rs].mx);
    t[p].mxh = max(t[ls].mxh, t[rs].mxh);
}
void Cov(int p, int v, int hv) {
    t[p].mx = v;
    t[p].mxh = max(t[p].mxh, hv);
    t[p].cov = v;
    t[p].covh = max(t[p].covh, hv);
}
void Add(int p, int v, int hv) {
    if (t[p].cov != inf) {
        Cov(p, t[p].cov + v, t[p].cov + hv);
        return;
    }
    t[p].mxh = max(t[p].mxh, t[p].mx + hv);
    t[p].addh = max(t[p].addh, t[p].add + hv);
    t[p].add += v;
    t[p].mx += v;
}
void PushDown(int p) {
    if (t[p].add || t[p].addh) {
        Add(ls, t[p].add, t[p].addh);
        Add(rs, t[p].add, t[p].addh);
        t[p].add = t[p].addh = 0;
    }
    if (t[p].cov != inf) {
        Cov(ls, t[p].cov, t[p].covh);
        Cov(rs, t[p].cov, t[p].covh);
        t[p].cov = inf;
    }
}
void BuildTree(int p, int l, int r, int *a) {
    t[p].add = t[p].addh = 0;
    t[p].cov = inf;
    t[p].covh = -inf;
    if (l == r) {
        t[p].mx = t[p].mxh = a[l];
        return;
    }
    BuildTree(lson, a), BuildTree(rson, a);
    PushUp(p);
}
void ModifyAdd(int p, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        Add(p, v, v);
        return;
    }
    PushDown(p);
    if (x <= mid) ModifyAdd(lson, x, y, v);
    if (y >  mid) ModifyAdd(rson, x, y, v);
    PushUp(p);
}
void ModifyCov(int p, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        Cov(p, v, v);
        return;
    }
    PushDown(p);
    if (x <= mid) ModifyCov(lson, x, y, v);
    if (y >  mid) ModifyCov(rson, x, y, v);
    PushUp(p);
}
int QueryMax(int p, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[p].mx;
    PushDown(p);
    if (y <= mid) return QueryMax(lson, x, y);
    if (x >  mid) return QueryMax(rson, x, y);
    return max(QueryMax(lson, x, y), QueryMax(rson, x, y));
}
int QueryMaxh(int p, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[p].mxh;
    PushDown(p);
    if (y <= mid) return QueryMaxh(lson, x, y);
    if (x >  mid) return QueryMaxh(rson, x, y);
    return max(QueryMaxh(lson, x, y), QueryMaxh(rson, x, y));
}
int n, m, a[MAXN];
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    BuildTree(1, 1, n, a);
    cin >> m;
    while (m--) {
        char op; int x, y, z;
        cin >> op >> x >> y;
        if (op == 'Q') {
            cout << QueryMax(1, 1, n, x, y) << '\n';
        }
        else if (op == 'A') {
            cout << QueryMaxh(1, 1, n, x, y) << '\n';
        }
        else if (op == 'P') {
            cin >> z;
            ModifyAdd(1, 1, n, x, y, z);
        }
        else if (op == 'C') {
            cin >> z;
            ModifyCov(1, 1, n, x, y, z);
        }
    }
    return 0;
}
```

# 线段树优化建图

## [CF786B Legacy](https://www.luogu.com.cn/problem/CF786B)

![线段树优化建图](./线段树优化建图.png)

然后点和点就正常连边，点和区间连边就向下递归即可。

具体见代码

```cpp
// Legacy
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e5 + 10;
const int MAXP = MAXN << 3, MAXE = MAXP * 8 + MAXN * 20;
int n, q, s;
struct Edge {
    int v, nx, w;
} e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w) {
    e[idx] = {v, h[u], w}, h[u] = idx++;
}
ll dis[MAXP];
bool vis[MAXP];
void Dijkstra(int s) {
    memset(dis, 0x3f, sizeof dis);
    memset(vis, 0, sizeof vis);
    std::priority_queue<std::pair<ll, int> > pq;
    dis[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        if (vis[u]) continue;
        vis[u] = true;
        for (int i = h[u]; ~i; i = e[i].nx) {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                if (!vis[v]) pq.push({-dis[v], v});
            }
        }
    }
}
#define ls (t[p].lso)
#define rs (t[p].rso)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
    int lso, rso;
} t[MAXP];
int cnt;
int rtout, rtin; // 出树根
int out[MAXN], in[MAXN]; // 入、出树节点编号
void BuildTreeout(int p, int l, int r) { // 出树
    if (l == r) {
        out[l] = p;
        return;
    }
    if (!ls) ls = ++cnt;
    if (!rs) rs = ++cnt;
    BuildTreeout(lson), BuildTreeout(rson);
    AddEdge(ls, p, 0); AddEdge(rs, p, 0);
}
void BuildTreein(int p, int l, int r) { // 入树
    if (l == r) {
        in[l] = p;
        return;
    }
    if (!ls) ls = ++cnt;
    if (!rs) rs = ++cnt;
    AddEdge(p, ls, 0); AddEdge(p, rs, 0);
    BuildTreein(lson), BuildTreein(rson);
}
void Modify1(int p, int l, int r, int u, int x, int y, int w) {
    if (x <= l && r <= y) { AddEdge(u, p, w); return; }
    if (x <= mid) Modify1(lson, u, x, y, w);
    if (y >  mid) Modify1(rson, u, x, y, w);
}
void Modify2(int p, int l, int r, int x, int y, int v, int w) {
    if (x <= l && r <= y) { AddEdge(p, v, w); return; }
    if (x <= mid) Modify2(lson, x, y, v, w);
    if (y >  mid) Modify2(rson, x, y, v, w);
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    memset(h, -1, sizeof h);
    cin >> n >> q >> s;
    BuildTreeout(rtout = ++cnt, 1, n);
    BuildTreein(rtin = ++cnt, 1, n);
    for (int i = 1; i <= n; ++i) {
        AddEdge(out[i], in[i], 0);
        AddEdge(in[i], out[i], 0);
    }
    while (q--) {
        int op, v, l, r, w;
        cin >> op >> v >> l;
        if (op == 1) {
            cin >> w;
            AddEdge(out[v], in[l], w);
        }
        if (op == 2) {
            cin >> r >> w;
            Modify1(rtin, 1, n, out[v], l, r, w);
        }
        if (op == 3) {
            cin >> r >> w;
            Modify2(rtout, 1, n, l, r, in[v], w);
        }
    }
    Dijkstra(out[s]);
    for (int i = 1; i <= n; ++i) {
        auto d = dis[in[i]];
        if (d == 0x3f3f3f3f3f3f3f3fll) cout << "-1 ";
        else cout << d << ' ';
    }
    return 0;
}
```

## [P6348 [PA 2011] Journeys](https://www.luogu.com.cn/problem/P6348)

如果 $\log^2 n$ 连区间空间会爆炸。

那么我们找一个虚点，这些区间全部连向它，就最多 $2 \log n$ 条双向边。

然后可以跑 dij，因为边权只有 0 1，所以可以：

```cpp
void Dijkstra(int s) {
    memset(dis, 0x3f, sizeof dis);
    memset(vis, 0, sizeof vis);
    std::deque<int> dq;
    dis[s] = 0;
    dq.push_back(s);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = h[u]; ~i; i = e[i].nx) {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                if (w) dq.push_back(v);
                else dq.push_front(v);
            }
        }
    }
}
```
