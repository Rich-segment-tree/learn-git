# AC 自动机

前置：KMP  Trie

首先把每个串插入进来

```cpp
struct Node {
    int fail; // 以该节点为结尾的串的后缀有最大公共长度的前缀的结尾编号
    int son[26];
    int num; // 经过该节点的模式串个数（构建后含义变化）
    int vis; // 标记访问（用于 Query2 暴力跳 fail）
} t[MAXTRIE];
int cnt;
Trie() { cnt = 0; }
void Clear() { cnt = 0; }
int NewNode() {
    int p = ++cnt;
    t[p].fail = t[p].num = t[p].vis = 0;
    memset(t[p].son, 0, sizeof t[p].son);
    return p;
}
void Insert(const char *s) {
    int p = 0;
    for (int i = 1; s[i]; ++i) {
        int &son = t[p].son[s[i] - 'a'];
        if (!son) son = NewNode();
        p = son;
    }
    ++t[p].num;
}
```

然后 Build

```cpp
    void Build() {
        std::queue<int> q;
        for (int i = 0; i < 26; ++i)
            if (t[0].son[i])
                q.push(t[0].son[i]);
        while (!q.empty()) {
            int p = q.front(); q.pop();
            for (int i = 0; i < 26; ++i) {
                int &son = t[p].son[i];
                if (son) {
                    t[son].fail = t[t[p].fail].son[i];
                    q.push(son);
                    ++in[t[son].fail];
                }
                else son = t[t[p].fail].son[i];
            }
        }
```

手玩一下可以发现，如果 i 节点所有儿子都没法匹配的话，跳到其 fail 指针去尝试匹配最“划算”。感性理解一下。可以手玩 hers his she i 四个单词。

我们把一个点指向其 fail 看作一条起点为这个点，终点为其 fail 的有向边。感性理解可以发现，它**永远往上层走**，说明用这种有向边连接所有节点构成的图是 **DAG**，可以 Topo 了。

```cpp
		for (int i = 1; i <= cnt; ++i)
			if (!in[i]) q.push(i);
		while (!q.empty()) {
			int p = q.front(); q.pop();
			int f = t[p].fail;
			if (!f) continue;
			t[f].num += t[p].num;
			if (!--in[f]) q.push(f);
		}
	}
```

然后 Topo，每个点的 fail 的 num += 这个点的 num

Topo 完，num[p] 表示由根到 p 构成的字符串 s，所有模式串中有多少个串以 s 作为后缀。





TODO


