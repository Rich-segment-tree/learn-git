# KMP

## [P4391 [BalticOI 2009] Radio Transmission 无线传输](https://www.luogu.com.cn/problem/P4391)

ans=n-next[n]

## [P1470 [USACO2.3] 最长前缀 Longest Prefix](https://www.luogu.com.cn/problem/P1470)

设 $dp_i$ 为以 $i$ 结尾的字符串可否拆成 $P$ 中的元素。

首先 kmp 求出 $P$ 中每个元素在 $s$ 中出现的位置，然后其结尾的 dp 值 = true

然后传递就是了。

```C++
rep(i, 1, m)
	rep(j, 1, n)
		if(pl[j][i]) // j 字符串出现过，且结尾是 i
			dp[i] |= dp[i - p[j].length() + 1]; // +1 因为前面预处理时把它的长度 +1 
```

