# ExKMP

求一个 $z$ 函数数组 $z$，为字符串与其每一个后缀的 LCP 的长度

（1 based）

首先 $z_1 = len$，于是从 2 开始，$l = 0, r = 0$。

```cpp
void GetZ(const char *c) {
    int lc = strlen(c + 1);
    z[1] = lc;
    for (int i = 2, l = 0, r = 0; i <= lc; i++) {
        if (i <= r) z[i] = min(z[i - l + 1], r - i + 1);
        while (i + z[i] <= lc && c[i + z[i]] == c[z[i] + 1]) ++z[i];
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
}
```

$[l, r]$ 表示找到的以 $l$ 开头最大的，$r$ 结尾的与字符串前缀匹配。

![](ExKMP_1.png)

上图完全解释了暴力后移的原因。

当然，如果暴力到 $r$ 后面，那么正如 `if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;` 要更新。

时间复杂度 $O(n)$。

那么对于匹配呢：比如：$b$ 与 $a$ 的每一个后缀的 LCP 长度数组 $p$。

![](ExKMP_2.webp)

这个 0 based 的图，看看即可。

所以要求 $b$ 的 z 函数， 

```cpp
void ExKmp(const char *a, const char *b) {
    GetZ(b);
    int la = strlen(a + 1);
    for (int i = 1, l = 0, r = 0; i <= la; i++) {
        if (i <= r) p[i] = min(z[i - l + 1], r - i + 1); // 去 b 的 z 函数里面找
        while (i + p[i] <= la && a[i + p[i]] == b[p[i] + 1]) ++p[i];
        if (i + p[i] - 1 > r) l = i, r = i + p[i] - 1;
    }
}
```

## [P5410 【模板】扩展 KMP/exKMP（Z 函数）](https://www.luogu.com.cn/problem/P5410)

板子