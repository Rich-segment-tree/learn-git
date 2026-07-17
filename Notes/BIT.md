# 树状数组

## [P1908 逆序对](https://www.luogu.com.cn/problem/P1908)

没什么好讲的，值域树状数组，虽然是 $10^9$ 只要离散化就行了。**离散化一定要新开一个数组啊！！！**离散化我这题用的 map 。

## [P5459 [BJOI2016] 回转寿司](https://www.luogu.com.cn/problem/P5459)

静态区间和，~~无脑~~前缀和。令前缀和数组为 $s$ 。

就是要找到区间 $[l, r]$ ，使得它的区间和 $\ge L$ 。 $\le R$ 。求区间个数。

即 $L \le s_r - s_{l - 1} \le R$ ，于是可以推出 $s_r - R \le s_{l - 1} \le s_r - L$ 。

那么我们枚举区间右端点 $r$ ，统计值域树状数组中有多少个 $s$ 满足 $s_r - R \le s \le s_r - L$ ，$O(n \log n)$ 完成问题。

### 坑点

很明显 $l \in [1, r]$ ，那么 $l - 1 \in [0, r - 1]$ 。所以刚开始时要把 $s_0$ 插入进树状数组中，离散化的时候也要加个 0 进去。

本题统计答案时：

```cpp
rep(i, 1, n) {
    ll vl = s[i] - R;
    ll vr = s[i] - L;
    int rl = find(vl), rr = find(vr + 1) - 1;
    ans += query(rl, rr);
    add(find(s[i]), 1);
}
```

第五行，我们 `find(vl)` 时 `lower_bound` 找大于等于它的，没毛病，但是 `find(vr)` 时应该找排名小于等于它的。

给个通用的离散化模板：

```cpp
int rk[MAXN];
int Rank(int x) {
    return lower_bound(rk + 1, rk + n + 1, x) - rk;
}
int main() {
    // 复制一遍数组;
    sort(rk + 1, rk + n + 1);
    return 0;
}
```

## [P2717 寒假作业](https://www.luogu.com.cn/problem/P2717)

就是找到区间 $[l, r]$ ，使它的平均值 $\ge k$ 。问区间个数。

那么输入时的每一个 $a_i$ ，我们都 `a[i] -= k;` 。之后再前缀和。

这个时候，区间和 $\ge 0$ 的区间平均值都 $\ge k$

然后和 P5459 差不多的做法。

## [P1972 [SDOI2009] HH的项链](https://www.luogu.com.cn/problem/P1972)

这个题在线做还是非常 ~~difficult~~ 的。如果固定了右端点，左端点随便动我们还是可以做的。

那么我们离线做：

```cpp
struct question {
    int l, r, id;
    bool operator < (const seg &b) const { // 按照右端点排序时我们重载小于号
        return r < b.r;
    }
} ask[N];
int ans[N];
```

然后将 ask 数组 sort 一下，然后记录一个我们已处理的区间的右端点的后一位 right 。刚开始没有处理区间，那么后一位 `right = 1` 。

那么我们先枚举排序后的问题，然后将 $[right, ask[i].r]$ 的信息处理了，之后 `right = ask[i].r + 1;`， 记录这个问题的答案即可。

如何处理 $[right, ask[i].r]$ 的信息呢？

我们发现，如果我们右端点 right 处的贝壳种类是 a[j] ，那么 $[1, right - 1]$ 上所有 a[j] 贝壳就可以忽略了，因为一种贝壳只算一次，已有的 a[j] 贝壳的信息现在都在 right 上了，并且我们已经按照右端点进行排序了。

我们枚举一个 $j :right \to ask[i].r$ ，$j$ 贝壳的种类是 $a_j$ ，如果 $a_j$ 这个种类之前出现过，就抹除那次的信息。然后将这个点的信息插入树状数组中，再标记 $a_j$ 这个颜色在 $j$ 位置出现过了。

```cpp
rep(i, 1, m) // 枚举问题
{
    rep(j, right, ask[i].r)
    {
        if(pos[a[j]] != 0) // 之前出现过了
            T.add(pos[a[j]], -1); // 将这条信息删除
        T.add(j, 1); // 插入 j 点的信息
        pos[a[j]] = j; // 标记
    }
    right = ask[i].r + 1;
    ans[ask[i].id] = T.query(ask[i].l, ask[i].r); // 记录答案
}
```
