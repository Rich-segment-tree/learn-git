# Trie

## [P2580 于是他错误的点名开始了](https://www.luogu.com.cn/problem/P2580)

字典树板子题。

## [P10471 最大异或对 The XOR Largest Pair](https://www.luogu.com.cn/problem/P10471)

01 Trie 板子题

```cpp
class Trie {
  private:
    struct Node {
        int son[2];
        bool end;
        Node() { son[0] = son[1] = -1; }
    } t[N << 5];
    int cnt;
    int NewNode() { return ++cnt; }
  public:
    void Insert(int x) {
        int p = 0;
        pre(i, 31, 0) {
            int t = GetBit(x, i);
            if(t[p].son[t] == -1) // 没有就新建
                t[p].son[t] = NewNode();
            p = t[p].son[t];
        }
        t[p].end = true;
    }
    int Find(int x) {
        int res = 0, p = 0;
        pre(i, 31, 0) {
            int t = GetBit(x, i);
            if(t_[p].son[t ^ 1] == -1) // 不能走就算了
                p = t_[p].son[t];
            else {
                p = t_[p].son[t ^ 1]; // 能走就会对答案有贡献
                res += Bin(i);
            }
        }
        return res;
    }
    int Max() {
        int res = 0;
        rep(i, 1, n) // 每一个都去找
            res = max(res, Find(a[i]));
        return res;
    }
} T;
```

## [P2922 [USACO08DEC] Secret Message G](https://www.luogu.com.cn/problem/P2922)

字典树沿途都加一遍。

```cpp
int Find(int a[], int len) {
    int p = 0, ans = 0;
    rep(i, 1, len) {
        if(t[p].son[a[i]] == -1)
            return ans; // 没有了就真的没有了
        p = t[p].son[a[i]];
        ans += t[p].end; // 沿途的是它的前缀
    }
    ans += t[p].pass; // 加上后缀
    ans -= t[p].end; // 减去重复的
    return ans;
}
```

## [P4551 最长异或路径](https://www.luogu.com.cn/problem/P4551)

异或就很牛逼，a ^ b ^ b = a;

$dis_{u, v} = dis_{1, u}\ xor\  dis_{1, v}$ 

全部算出来，扔进字典树即可。