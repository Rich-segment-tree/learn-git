# Topo

## [P4017 最大食物链计数](https://www.luogu.com.cn/problem/P4017)

topo 一下即可。

## [P3074 [USACO13FEB] Milk Scheduling S](https://www.luogu.com.cn/problem/P3074)

Topo 一下，但是要记录当前节点的结果 $res_u$，以及它前提条件中的最大值 $before_u$，然后代码长这样：

```cpp
void Topo() {
    Queue<int, N> q;
    rep(i, 1, n) 
        if(in[i] == 0)
            q.Push(i);
    while(!q.Empty()) {
        int u = q.Front();
        q.Pop();
        res[u] = before[u] + t[u];
        ans = max(ans, res[u]);
        for(int i = C.head[u]; i != -1; i = C.e[i].nxt) {
            int v = C.e[i].v;
            --in[v];
            before[v] = max(before[v], res[u]);
            if(in[v] == 0) q.Push(v);
        }
    }
}
```

Topo 很简单的，都是板子然后套上去，不写了。