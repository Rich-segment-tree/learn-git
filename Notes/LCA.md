# LCA

## [P3884 [JLOI2009] 二叉树问题](https://www.luogu.com.cn/problem/P3884)

就改了 $dis$ 的定义，板子题。

$dis_{u, v} = (depth_x - depth_{Lca(x, y)}) * 2 + depth_y - depth_{Lca(x, y)}$

## [P2420 让我们异或吧](https://www.luogu.com.cn/problem/P2420)

板子题，只是改成了异或。

```cpp
fa[u][0][0] = f;
fa[u][0][1] = len;
rep(i, 1, 21) {
    fa[u][i][0] = fa[fa[u][i - 1][0]][i - 1][0];
    fa[u][i][1] = fa[u][i - 1][1] ^ fa[fa[u][i - 1][0]][i - 1][1];
}
```

## [P5002 专心OI - 找祖先](https://www.luogu.com.cn/problem/P5002)

```cpp
void Dfs(int u, int f) {
    for(int i = C.head[u]; i != -1; i = C.e[i].nxt) {
        int v = C.e[i].v;
        if(v == f) continue;
        Dfs(v, u);
        ans[u] += son[u] * son[v]; // 已经有的 * 新来的
        son[u] += son[v];
    }
    ans[u] += son[u]; // 还有儿子和自己
    ans[u] *= 2;
    ++son[u]; // 自己这颗子树
    ++ans[u]; // 自己到自己
}
```

## [P3128 [USACO15DEC] Max Flow P](https://www.luogu.com.cn/problem/P3128)

点的树上差分。

`++res[x], ++res[y], –res[Lca(x, y)], –res[fa[Lca(x, y)][0]];`

然后后序遍历累加，最后所有点的 res 取 max

## [P3258 [JLOI2014] 松鼠的新家](https://www.luogu.com.cn/problem/P3258)

还是点的树上差分。

但是

```cpp
for(int i = 2; i <= n; ++i)
    res[a[i]]--;
//因为我们把既作为起点又做为终点的点算了两次，现在把这些点的权值减一即可 
```

## [P5836 [USACO19DEC] Milk Visits S](https://www.luogu.com.cn/problem/P5836)

把 LCA 改成判断：fa 可以存很多信息的。

```cpp
rep(i, 1, 21) {
    fa[u][i][0] = fa[fa[u][i - 1][0]][i - 1][0];
    fa[u][i][1] = (fa[u][i - 1][1] || fa[fa[u][i - 1][0]][i - 1][1]);
    fa[u][i][2] = (fa[u][i - 1][2] || fa[fa[u][i - 1][0]][i - 1][2]);
}
bool Lca(int x, int y, char kind) {
    int k = (kind == 'H' ? 1 : 2);
    if(x == y) {
        if(cow[x] == kind) return true;
        else return false;
    }
    if(depth[x] < depth[y])
        swap(x, y);
    pre(s, 21, 0) {
        if(depth[fa[x][s][0]] >= depth[y]) {
            if(fa[x][s][k])
                return true;
            x = fa[x][s][0];
        }
    }
    if(x == y) {
        if(cow[x] == kind) return true;
        else return false;
    }
    pre(s, 21, 0) {
        if(fa[x][s][0] != fa[y][s][0]) {
            if(fa[x][s][k] || fa[y][s][k])
                return true;
            x = fa[x][s][0];
            y = fa[y][s][0];
        }
    }
    if(fa[x][0][k] || fa[y][0][k])
        return true;
    else return false;
}
```

## [P4427 [BJOI2018] 求和](https://www.luogu.com.cn/problem/P4427)

 $k$ 很小，暴力求每个的 $k$ 次方

```cpp
void Dfs(int u, int f) {
    dep[u] = dep[f] + 1;
    fa[u][0] = f;
    rep(i, 1, 50) // 前面的深度累加
        pre[u][i] = (pre[f][i] + Qpow(dep[u], i) + p) % p;
    rep(i, 1, 20)
        fa[u][i] = fa[fa[u][i - 1]][i - 1];
    for(int i = C.head[u]; i != -1; i = C.e[i].nxt) {
        int v = C.e[i].v;
        if(v == f) continue;
        Dfs(v, u);
    }
}
while(m--) {
    int a, b, k;
    Read(a, b, k);
    int t = Lca(a, b);
    ll res1 = (pre[a][k] + pre[b][k] + p) % p;
    ll res2 = (pre[t][k] + pre[fa[t][0]][k] + p) % p;
    Write((res1 - res2 + p) % p, '\n');
}
```

## [P3398 仓鼠找 sugar](https://www.luogu.com.cn/problem/P3398)

if $dis_{a, b} + dis_{c, d} \ge dis_{a, c} + dis_{b, d}$

Yes

或：

**如果两条路径相交，那么一定有一条路径的 LCA 在另一条路径上**

判断一个节点x，是否在路径s-t上需要满足如下几个条件：

$dis_{s, t} = dis_{x, s} + dis_{x, t}$ 即可。

## [P4281 [AHOI2008] 紧急集合 / 聚会](https://www.luogu.com.cn/problem/P4281)

把 `Lca(x, y), Lca(x, z), Lca(y, z), Lca(x, Lca(y, z)) `都搞出来

然后算每个到 x, y, z 的距离，求最小即可。

## [P1967 [NOIP 2013 提高组] 货车运输](https://www.luogu.com.cn/problem/P1967)

先跑一遍最小生成树，然后重新建树，搞好 LCA。

dis 也搞一下：

```cpp
rep(i, 1, 20) rep(j, 1, n)
        fa[j][i] = fa[fa[j][i - 1]][i - 1],
        dis[j][i] = min(dis[j][i - 1], dis[fa[j][i - 1]][i - 1]);
int Lca(int x, int y) {
    if(!U.query(x, y)) return -1;
    if(depth[x] < depth[y]) swap(x, y);
    int res = INF;
    for(int s = 21; s >= 0; --s)
        if(depth[fa[x][s]] >= depth[y])
            res = min(res, dis[x][s]), x = fa[x][s]; // 统计所有路上的最小值
    if(x == y) return res;
    for(int s = 21; s >= 0; --s)
        if(fa[x][s] != fa[y][s])
            res = min({res, dis[x][s], dis[y][s]}), x = fa[x][s], y = fa[y][s];
    return min({res, dis[x][0], dis[y][0]});
}
```

## [P6374 「StOI-1」树上询问](https://www.luogu.com.cn/problem/P6374)

正常 Lca，然后统计个子树大小

**所以发现z不在路径上时，就可以直接输0。**

就是以 z 为根的子树的节点数量减去 x 所在 z 的子树的节点数量。如果 z 在 y 通往x y的 LCA 的 道路上则反之。
