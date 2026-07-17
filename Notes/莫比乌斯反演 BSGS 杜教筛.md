[TOC]

# 莫比乌斯反演

## 莫比乌斯函数 $\mu(x)$

$$
\mu(x) = 
\begin{cases}
1& &x = 1 \\
(-1)^k& &x = p_1 p_2 p_3 \cdots p_k \\
0& &x 存在平方因子
\end{cases}
$$

### 重要性质：<mark>$\sum\limits_{d|n} \mu(d) = [n == 1]$</mark>

证明：

- $n = 1$ 显然；

- $n \neq 1$ 考虑 $n = p_1^{a_1} p_2^{a_2} \cdots p_k^{a_k}$
  
  $ \begin{aligned}
    &\ \ \ \ \sum_{d|n} \mu(d) \\
    &= \mu(1) + \mu(p_1) + \cdots + \mu(p_k) + \mu(p_1 p_2) + \cdots + \mu(p_{k - 1} p_k) + \cdots + \mu(p_1 p_2 \cdots p_k) \\
    &= (-1)^0 C_k^0 + (-1)^1 C_k^1 + \cdots + (-1)^k C_k^k \\
    &= (1 - 1)^k = 0
    \end{aligned}$

### $\mu(n)$ 的线性筛

```cpp
int mu[N];
void PrimeMu(int n) {
    primecnt = 0;
    mu[1] = 1;
    rep(i, 2, n) isprime[i] = 1;
    isprime[1] = false;
    rep(i, 2, n) {
        if(isprime[i]) {
            prime[++primecnt] = i;
            mu[i] = -1;
        }
        for(int j = 1; j <= primecnt && i * prime[j] <= n; ++j) {
            isprime[i * prime[j]] = false;
            if(i % prime[j] == 0) {
                mu[i * prime[j]] = 0; // 显然存在平方因子
                break;
            }
            mu[i * prime[j]] = -mu[i];
        }
    }
}
```

## 积性函数

若函数 $f(x)$ 满足 $f(ab) = f(a)f(b)$ 其中 $a, b$ 互质，就是积性函数。

如果没有 $a, b$ 互质这个约束，就是完全积性函数。

积性函数可以发现：如果 $x = p_1^{a_1} p_2^{a_2} \cdots p_k^{a_k}$，那么 $f(x) = f(p_1^{a_1}) f(p_2^{a_2}) \cdots f(p_k^{a_k})$。

常见积性函数：

- $\varphi(x)$ 欧拉函数；
- $\mu(x)$ 莫比乌斯函数；
- $k$ 为定值时，$\gcd(x, k)$；
- $d(x)$ $x$ 正因子数量；
- $I(x) = 1$ 恒等于 $1$；
- $Id(x) = x$；
- $\varepsilon(x) = [x == 1]$。

## 狄利克雷卷积

### 定义

形如以下式子：
$h(n) = \sum_{d|n} f(d)g(\frac{n}{d})$

也可以写成：
$h(n) = \sum_{ab = n} f(a)g(b)$

一般简记为 $h = f * g$。

### 性质

1. 交换律，结合律，分配律；

2. 记 $\varepsilon(x) = [x == 1]$ ，不难发现对于所有函数都有 $f * \varepsilon = \varepsilon * f = f$，故 $\varepsilon(x)$ 是狄利克雷卷积的单位元；

3. 如果 $f * g = \varepsilon$，称函数 $g$ 和 $f$ 互为逆元，记作 $g = f^{-1}$。

由于莫比乌斯函数满足 $\sum\limits_{d|n} \mu(d) = [n == 1]$，可以看作 $\mu * I = \varepsilon$，可以发现 **$\mu$ 和 $I$ 互为逆元**。

### 比较重要的例子

<mark>$\mu * I = \varepsilon$ $\varphi * I = Id$ $Id * \mu = \varphi$</mark>

## 莫比乌斯反演

如果 $f(n) = \sum\limits_{d|n} g(d)$，那么 $g(n) = \sum\limits_{d|n} \mu(d)f(\frac{n}{d})$。

前一个式子表示的就是 $f = g * I$，两边同乘 $\mu$ 得到 $f * \mu = g$。

## 一些例子

### $\varphi(n) = \sum\limits_{d|n} \mu(d) \frac{n}{d}$

就是要证明 $\varphi = \mu * Id \rightarrow Id = I * \varphi$ （也就是 $\sum\limits_{d|n} \varphi(d) = n$）
$\begin{aligned}
&\ \ \ \ Id \\
&= \sum_{i = 1}^n \sum_{j = 1}^n [\gcd(i, n) == j] \\
&= \boxed{\sum_{j|n}} \sum_{i = 1}^{\frac{n}{j}} [\gcd(i \times j, n) == j] \\
&= \sum_{j|n} \sum_{i = 1}^{\frac{n}{j}} [\gcd(i, \frac{n}{j}) == 1] \\
&= \sum_{j|n} \varphi(\frac{n}{j}) = I * \varphi
\end{aligned}
$

$\boxed{\text{将枚举的公因数提到最外层！}}$

### $\sum\limits_{i = 1}^{n} \sum\limits_{j = 1}^m [\gcd(i, j) == 1] = \sum\limits_{d = 1}^{min(n, m)} \mu(d) \left\lfloor \frac{n}{d} \right\rfloor \left\lfloor \frac{m}{d} \right\rfloor$

$$
\begin{aligned}
&\ \ \ \ \sum_{i = 1}^{n} \sum_{j = 1}^m [\gcd(i, j) == 1]\\
&= \sum_{i = 1}^{n} \sum_{j = 1}^m \sum_{d|\gcd(i, j)} \mu(d) \\
&= \sum_{i = 1}^{n} \sum_{d|i} \mu(d) \left\lfloor \frac{m}{d} \right\rfloor \\
&= \sum_{d = 1}^{min(n, m)} \mu(d) \left\lfloor \frac{n}{d} \right\rfloor \left\lfloor \frac{m}{d} \right\rfloor
\end{aligned}
$$

$\boxed{\text{将}\ [\gcd(i, j) == 1]\ \text{替换成}\ \sum\limits_{d|\gcd(i, j)} \mu(d)}$

### $\sum\limits_{i = 1}^{n} \sum\limits_{j = 1}^m \gcd(i, j) = \sum\limits_{d = 1}^{min(n, m)} \varphi(d) \left\lfloor \frac{n}{d} \right\rfloor \left\lfloor \frac{m}{d} \right\rfloor$

$\sum\limits_{d|n} \varphi(d) = n$

$$
\begin{aligned}
&\ \ \ \ \sum_{i = 1}^{n} \sum_{j = 1}^m \gcd(i, j) \\
&= \sum_{i = 1}^{n} \sum_{j = 1}^m \sum_{d|\gcd(i, j)} \varphi(d) \\
&= \sum_{i = 1}^{n} \sum_{d|i} \varphi(d) \left\lfloor \frac{m}{d} \right\rfloor \\
&= \sum_{d = 1}^{min(n, m)} \varphi(d) \left\lfloor \frac{n}{d} \right\rfloor \left\lfloor \frac{m}{d} \right\rfloor
\end{aligned}
$$

$\boxed{\text{将}\ \gcd(i, j)\ \text{替换成}\ \sum\limits_{d|\gcd(i, j)} \varphi(d)}$

## 一些小技巧

$$
\sum_{i = 1}^n \sum_{j = 1}^m [\gcd(i, j) == k] = \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{m}{k} \rfloor} [\gcd(i, j) == 1] = \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{m}{k} \rfloor} \sum_{d|\gcd(i, j)} \mu(d) = \sum_{d = 1}^{\lfloor \frac{min(n, m)}{k} \rfloor} \left\lfloor \frac{n}{kd} \right\rfloor \left\lfloor \frac{m}{kd} \right\rfloor \mu(d) \\

\sum_{i = 1}^n \sum_{j = 1}^m [k|\gcd(i, j)] = \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{m}{k} \rfloor} [1|\gcd(i, j)] = \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{m}{k} \rfloor} 1 = \left\lfloor \frac{n}{k} \right\rfloor \left\lfloor \frac{m}{k} \right\rfloor \\
$$

## [P1390 公约数的和](https://www.luogu.com.cn/problem/P1390)

是个上三角。

$\displaystyle \sum_{i = 1}^n \sum_{j = i + 1}^n \gcd(i, j) = \frac{1}{2} \left( \sum_{i = 1}^n \sum_{j = 1}^n \gcd(i, j) - \sum_{i = 1}^n \gcd(i, i) \right) = \frac{1}{2} \left( \sum_{d = 1}^n \varphi(d) \left( \left\lfloor \frac{n}{d} \right\rfloor \right)^2 - \frac{n(n + 1)}{2} \right)$

只有一次询问不用分块。

## [P2522 [HAOI2011] Problem b](https://www.luogu.com.cn/problem/P2522)

求的就是 $\sum\limits_{i = a}^b \sum\limits_{j = c}^d [\gcd(i, j) == k]$

$$
\begin{aligned}
&\ \ \ \ \sum_{i = a}^b \sum_{j = c}^d [\gcd(i, j) == k] \\
&= \sum_{i = a}^b \sum_{j = 1}^d [\gcd(i, j) == k] - \sum_{i = a}^b \sum_{j = 1}^{c - 1} [\gcd(i, j) == k] \\
&= \sum_{i = 1}^b \sum_{j = 1}^d [\gcd(i, j) == k] - \sum_{i = 1}^{a - 1} \sum_{j = 1}^d [\gcd(i, j) == k] - \left( \sum_{i = 1}^b \sum_{j = 1}^{c - 1} [\gcd(i, j) == k] - \sum_{i = 1}^{a - 1} \sum_{j = 1}^{c - 1} [\gcd(i, j) == k]\right) \\ 
&= \sum_{i = 1}^b \sum_{j = 1}^d [\gcd(i, j) == k] - \sum_{i = 1}^{a - 1} \sum_{j = 1}^d [\gcd(i, j) == k] - \sum_{i = 1}^b \sum_{j = 1}^{c - 1} [\gcd(i, j) == k] + \sum_{i = 1}^{a - 1} \sum_{j = 1}^{c - 1} [\gcd(i, j) == k]
\end{aligned}
$$

设一个 $calc(n, m)$ 函数能求 $\sum\limits_{i = 1}^n \sum\limits_{j = 1}^m [\gcd(i, j) == k]$

那么 $ans = calc(b, d) - calc(a - 1, d) - calc(b, c - 1) + calc(a - 1, c - 1)$

考虑这个 $calc(n, m)$ 怎么求。

$$
\begin{aligned}
&\ \ \ \ \sum_{i = 1}^n \sum_{j = 1}^m [\gcd(i, j) == k] \\
&= \sum_{i = 1}^{\left\lfloor \frac{n}{k} \right\rfloor} \sum_{j = 1}^{\left\lfloor \frac{m}{k} \right\rfloor} [\gcd(i, j) == 1] \\
&= \sum_{i = 1}^{\left\lfloor \frac{n}{k} \right\rfloor} \sum_{j = 1}^{\left\lfloor \frac{m}{k} \right\rfloor} \sum_{d | \gcd(i, j)} \mu(d) \\
&= \sum_{d = 1}^{\left\lfloor \frac{n}{k} \right\rfloor} \mu(d) \left\lfloor \frac{n}{kd} \right\rfloor \left\lfloor \frac{m}{kd} \right\rfloor \\
\end{aligned}
$$

要数列分块。

```cpp
void Prime() {
    cnt = 0;
    for (int i = 2; i <= 5e4; ++i) isprime[i] = 1;
    isprime[0] = isprime[1] = 0;
    mu[1] = 1;
    for (int i = 2; i <= 5e4; ++i) {
        if (isprime[i]) {
            prime[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && i * prime[j] <= 5e4; ++j) {
            isprime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                mu[i * prime[j]] = 0;
                break;
            }
            mu[i * prime[j]] = -mu[i];
        }
    }
    for (int i = 1; i <= 5e4; ++i)
        premu[i] = premu[i - 1] + mu[i];
}
ll calc(int n, int m) {
    ll res = 0;
//    for (int d = 1; d <= min(n / k, m / k); ++d)
//        res += 1ll * mu[d] * (m / k / d) * (n / k / d);
    n = n / k, m = m / k;
    for (int l = 1, r; l <= min(n, m); l = r + 1) {
        r = min({n, m, n / (n / l), m / (m / l)});
        res += 1ll * (n / l) * (m / l) * (premu[r] - premu[l - 1]);
    }
    return res;
}
```

## [P2398 GCD SUM](https://www.luogu.com.cn/problem/P2398)

板子题

$\sum\limits_{i = 1}^n \sum\limits_{j = 1}^n \gcd(i, j) = \sum\limits_{d = 1}^{n} \varphi(d) \left( \left\lfloor \frac{n}{d} \right\rfloor \right)^2$

## [P3327 [SDOI2015] 约数个数和](https://www.luogu.com.cn/problem/P3327)

求 $\sum\limits_{i = 1}^n \sum\limits_{j = 1}^m d(ij)$。

很明显不保证 $i, j$ 互质，不能使用积性函数的性质。

先转化 $d(ij)$：

### <mark>$d(ij) = \sum\limits_{x|i} \sum\limits_{y|j} [\gcd(i, j) == 1]$</mark>

Why？

假设 $i = p_1^{a_1} p_2^{a_2} \cdots p_k^{a_k}, j = p_1^{b_1} p_2^{b_2} \cdots p_k^{b_k}$（允许指数为 0），那么 $ij = p_1^{a_1 + b_1} p_2^{a_2 + b_2} \cdots p_k^{a_k + b_k}$。

所以 $d(ij) = \prod\limits_{t = 1}^k (a_t  + b_t + 1)$

对于 $x = p_1^{c_1} p_2^{c_2} \cdots p_k^{c_k}, y = p_1^{d_1} p_2^{d_2} \cdots p_k^{d_k}$（允许指数为 0），且 $x|i, y|j$，那么怎样让 $\gcd(x, y) == 1$ 呢？

很明显，对于**每一个**质因子 $p_t$，$c_t == 0$ 或者 $d_t == 0$ 就可以了。

因为是每一个，这样处理后 $x, y$ 质因子没有交集，才可以让 $\gcd(x, y) == 1$。

那么对于**每一个**质因子 $p_t$，如果 $c_t == 0$，$d_t$ 有 $b_t + 1$ 种选法； 如果 $d_t == 0$，$c_t$ 有 $a_t + 1$ 种选法。但是要减去 $c_t == 0$ 且 $d_t == 0$ 多算的一次，就是 $a_t + b_t + 1$ 次。

不同质因子之间相对独立，是乘法原理，所以右式 $= \prod\limits_{t = 1}^k (a_t  + b_t + 1)$，两个式子一模一样，证毕。

- $
  \begin{aligned}
  &\ \ \ \ \sum_{i = 1}^n \sum_{j = 1}^m d(ij) \\
  &= \sum_{i = 1}^n \sum_{j = 1}^m \sum_{x|i} \sum_{y|j} [\gcd(i, j) == 1]
  \end{aligned}
  $

- 莫比乌斯函数搞一下：
    $
    \begin{aligned}
    &= \sum_{i = 1}^n \sum_{j = 1}^m \sum_{x|i} \sum_{y|j} \sum_{d|\gcd(x, y)} \mu(d)
    \end{aligned}
    $

- 把 $d$ 搞到最外面，$\mu(d)$ 顺便提出来：
    $
    \begin{aligned}
    &= \sum_{d = 1}^{min(n, m)}  \mu(d) \left( \sum_{i = 1}^n \sum_{j = 1}^m \sum_{x|i} \sum_{y|j} [d|\gcd(x, y)] \right)
    \end{aligned}
    $

- 先枚举 $x, y$：
    $
    \begin{aligned}
    &= \sum_{d = 1}^{min(n, m)}  \mu(d) \left( \sum_{x = 1}^n \sum_{y = 1}^m \left\lfloor \frac{n}{x} \right\rfloor \left\lfloor \frac{m}{y} \right\rfloor [d|\gcd(x, y)] \right) \\
    \end{aligned}
    $

- $\gcd(x, y)$ 是 $d$ 的倍数，这启发我们除以 $d$ 把后面的 $d$ 去掉：
    $
    \begin{aligned}
    &= \sum_{d = 1}^{min(n, m)}  \mu(d) \left( \sum_{x = 1}^{\lfloor \frac{n}{d} \rfloor} \sum_{y = 1}^{\lfloor \frac{m}{d} \rfloor} \left\lfloor \frac{n}{dx} \right\rfloor \left\lfloor \frac{m}{dy} \right\rfloor [1|\gcd(x, y)] \right) 
    &= \sum_{d = 1}^{min(n, m)}  \mu(d) \left( \sum_{x = 1}^{\lfloor \frac{n}{d} \rfloor} \sum_{y = 1}^{\lfloor \frac{m}{d} \rfloor} \left\lfloor \frac{n}{dx} \right\rfloor \left\lfloor \frac{m}{dy} \right\rfloor \right) \\
    &= \sum_{d = 1}^{min(n, m)}  \mu(d) \left( \sum_{x = 1}^{\lfloor \frac{n}{d} \rfloor} \left\lfloor \frac{n}{dx} \right\rfloor \right) \left( \sum_{y = 1}^{\lfloor \frac{m}{d} \rfloor}  \left\lfloor \frac{m}{dy} \right\rfloor \right) \\
    \end{aligned}
    $

- 比较好看了，设 $g(n) = \sum\limits_{i = 1}^n \left\lfloor \frac{n}{i} \right\rfloor$，很明显，一个 $g(n)$ 可以用数列分块 $\sqrt{n}$ 预处理。
    $
    \begin{aligned}
    &= \sum_{d = 1}^{min(n, m)}  \mu(d) g\left( \left\lfloor \frac{n}{d} \right\rfloor \right) g\left( \left\lfloor \frac{m}{d} \right\rfloor \right) \\
    \end{aligned}
    $

$\left\lfloor \frac{n}{d} \right\rfloor$ 和 $\left\lfloor \frac{m}{d} \right\rfloor$ 的取值不超过 $2(\sqrt{n} + \sqrt{m})$ 个，可以数列分块，$\mu(d)$ 直接前缀和即可。

```cpp
void Solve() {
    cin >> n >> m;
    ll res = 0;
    int up = min(n, m);
//    rep (d, 1, up)
//        res += 1ll * mu[d] * g[n / d] * g[m / d];
    for (int l = 1, r; l <= up; l = r + 1) {
        r = min({up, n / (n / l), m / (m / l)});
        res += 1ll * (premu[r] - premu[l - 1]) * g[n / l] * g[m / l];
    }
    cout << res << '\n';
}
```

## [P3911 最小公倍数之和](https://www.luogu.com.cn/problem/P3911)

$A_i, A_j$ 很烦，我们记录 $c_i$ 为 $i$ 在序列中出现的次数，让 $n$ 等于序列中的最大值。

所以要求：

$$
\begin{aligned}
&\ \ \ \ \sum_{i = 1}^n \sum_{j = 1}^n c_i c_j \operatorname{lcm}(i, j) \\
&= \sum_{i = 1}^n \sum_{j = 1}^n c_i c_j \frac{ij}{\gcd(i, j)} \\
&= \sum_{k = 1}^n \sum_{i = 1}^n \sum_{j = 1}^n [\gcd(i, j) == k] c_i c_j \frac{ij}{k} \\
&= \sum_{k = 1}^n \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{k} \rfloor} [\gcd(i, j) == 1] c_{ik} c_{jk} \frac{ik \cdot jk}{k} \\

&= \sum_{k = 1}^n k \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{k} \rfloor} [\gcd(i, j) == 1] c_{ik} c_{jk} ij \\

&= \sum_{k = 1}^n k \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{k} \rfloor} \left( \sum_{d|\gcd(i, j)} \mu(d) \right) c_{ik} c_{jk} ij \\

&= \sum_{k = 1}^n k \sum_{d = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{k} \rfloor} [d|\gcd(i, j)] \mu(d) c_{ik} c_{jk} ij \\

&= \sum_{k = 1}^n k \sum_{d = 1}^{\lfloor \frac{n}{k} \rfloor}  \mu(d) \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{k} \rfloor} [d|\gcd(i, j)] c_{ik} c_{jk} ij \\

&= \sum_{k = 1}^n k \sum_{d = 1}^{\lfloor \frac{n}{k} \rfloor}  \mu(d) \sum_{i = 1}^{\lfloor \frac{n}{kd} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{kd} \rfloor} [1|\gcd(i, j)] c_{ikd} c_{jkd} id \cdot jd \\

&= \sum_{k = 1}^n k \sum_{d = 1}^{\lfloor \frac{n}{k} \rfloor}  \mu(d) d^2 \sum_{i = 1}^{\lfloor \frac{n}{kd} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{kd} \rfloor} c_{ikd} c_{jkd} ij \\

&= \sum_{k = 1}^n k \sum_{d = 1}^{\lfloor \frac{n}{k} \rfloor}  \mu(d) d^2 \left( \sum_{i = 1}^{\lfloor \frac{n}{kd} \rfloor} i c_{ikd} \right) \left( \sum_{j = 1}^{\lfloor \frac{n}{kd} \rfloor} j c_{jkd} \right) \\

&= \sum_{k = 1}^n k \sum_{d = 1}^{\lfloor \frac{n}{k} \rfloor}  \mu(d) d^2 \left( \sum_{i = 1}^{\lfloor \frac{n}{kd} \rfloor} i c_{ikd} \right)^2 \\

&= \sum_{k = 1}^n k \sum_{kd = 1}^n  \mu(d) d^2 \left( \sum_{i = 1}^{\lfloor \frac{n}{kd} \rfloor} i c_{ikd} \right)^2 \\
\end{aligned}
$$

让 $T = kd$：

$$
\begin{aligned}
&= \sum_{T = 1}^n T \left( \sum_{d|T} \mu(d) d \right) \left( \sum_{i = 1}^{\lfloor \frac{n}{T} \rfloor} i c_{iT} \right)^2
\end{aligned}
$$

$\left( \sum\limits_{d|T} \mu(d) d \right)$ 可以预处理，预处理 $n \ln n$，然后每一次暴力计算 $\left( \sum\limits_{i = 1}^{\lfloor \frac{n}{T} \rfloor} i c_{iT} \right)^2$，也是 $n \ln n$，可以通过。

## [P3935 Calculating](https://www.luogu.com.cn/problem/P3935)

比较水的蓝。

首先 $\sum\limits_{i = l}^r f(i) = \sum\limits_{i = 1}^r f(i) - \sum\limits_{i = 1}^{l - 1} f(i)$。

就转化成求 $\sum\limits_{i = 1}^n f(i)$。

### $d(n) = \sum\limits_{i = 1}^n [i|n]$

这个式子显然。

很明显，推导如下：

$$
\begin{aligned}
&\ \ \ \ \sum_{i = 1}^n f(i) \\
&= \sum_{i = 1}^n \sum_{j = 1}^n [j|i] \\
&= \sum_{i = 1}^n \sum_{j = 1}^{\lfloor \frac{n}{i} \rfloor} [j|1] \\
&= \sum_{i = 1}^n \sum_{j = 1}^{\lfloor \frac{n}{i} \rfloor} 1 \\
&= \sum_{i = 1}^n \left\lfloor \frac{n}{i} \right\rfloor \\
\end{aligned}
$$

~~数列分块板子~~

## [P1829 [国家集训队] Crash的数字表格 / JZPTAB](https://www.luogu.com.cn/problem/P1829)

很简单，

$$
\sum_{i = 1}^n \sum_{j = 1}^m \operatorname{lcm}(i, j) = \sum_{T = 1}^{\min(n, m)} T \sum_{d|T} \mu(d)d (\sum_{i = 1}^{\lfloor \frac{n}{T} \rfloor} i) (\sum_{j = 1}^{\lfloor \frac{m}{T} \rfloor} j)
$$

如果用 $O(n \ln n)$ 预处理，按道理会超时，~~但是你谷评测快~~。

设 $f(n) = \sum\limits_{d|n} \mu(d) d$。

因为 $\mu$ 和 $Id$ 都是积性函数，那么这个也是积性函数（很草率吧）

很明显，$f(1) = 1$，$f(i) = -i + f(1) = -i + 1 f(i^k) = f(i) \ \ \ i \in \mathbb{P}$。

```cpp
    rep (i, 2, n) isprime[i] = 1;
    cnt = 0;
    isprime[1] = 1, f[1] = 1;
    rep (i, 2, n) {
        if (isprime[i]) prime[++cnt] = i, f[i] = (P + 1 - i);
        for (int j = 1; j <= cnt && (ll)i * prime[j] <= n; ++j) {
            isprime[i * prime[j]] = 0;
            if (i % prime[j] == 0) { // 存在平方因子，
                f[i * prime[j]] = f[i];
                break;
            }
            f[i * prime[j]] = f[i] * f[prime[j]];
        }
    }
```

如果 $i$ 和 $p$ 互质，直接积性函数。

否则，令 $i = p^k m$，$m$ 和 $p$ 互质，所以说 $i \cdot p = p^{k + 1}m$。

$f(i \cdot p) = \sum\limits_{d | (i \cdot p)} \mu(d)d$，很明显，$d$ 可以表示为 $p^t s$，其中 $0 \le t \le k + 1, s|m$。

直观感受一下，多了一个 $p$，指数超过 $2$ 的无用，那么所有有贡献的在 $i$ 中都出现过了，所以 $f(i \cdot p) = f(i)$。

# BSGS

解决 $a^x \equiv b \pmod{p}$，$p$ 是质数，  $a, p$ 互质，求最小非负整数 $x$。

令 $x = A \lceil\sqrt{p}\rceil - B, 0 \le A, B \le \lceil\sqrt{p}\rceil$，那么可以变形得到 $a^{A \lceil\sqrt{p}\rceil} \equiv ba^B \pmod{p}$。

暴力计算右边，用哈希表存储。再暴力计算左边，看看哈希表里有没有相同的。最后可能得到多个 $x$，取 $\min$

因为 $0 \le A, B \le \lceil\sqrt{p}\rceil$，所以时间复杂度根号级别，如果哈希表~~不慎~~用了 map 多一个 log。快速幂有可能还要多一个 log。反正不是很大。

# 杜教筛

记 $S(n) = \sum\limits_{i = 1}^n f(i)$。

$$
\begin{aligned}
&\ \ \ \ \sum_{i = 1}^n (f*g)(i) \\
&= \sum_{i = 1}^n \sum_{d|i} g(d) f\left( \frac{i}{d} \right) (dk = i)\\
&= \sum_{d = 1}^n g(d) \sum_{k = 1}^{\lfloor \frac{n}{d} \rfloor} f(k) \\
&= \sum_{d = 1}^n g(d) S\left(\left\lfloor \frac{n}{d} \right\rfloor\right) \\
\end{aligned}
$$

<mark>$\displaystyle \large \therefore g(1)S(n) = \sum_{i = 1}^n (f*g)(i) - \sum_{i = 2}^n g(i)S\left(\left\lfloor \frac{n}{i} \right\rfloor\right)$</mark>

所以只要找到合适的 $g$ 函数就可以了。

```cpp
//【模板】杜教筛
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXPRI = (1 << 24) + 1;
bool ispri[MAXPRI];
int pri[MAXPRI], cnt;
int mu[MAXPRI], phi[MAXPRI];
ll premu[MAXPRI], prephi[MAXPRI];
void PreDo(int n = MAXPRI - 1) {
    for (int i = 2; i <= n; ++i) ispri[i] = true;
    mu[1] = 1, phi[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (ispri[i]) {
            pri[++cnt] = i;
            mu[i] = -1;
            phi[i] = i - 1;
        }
        for (int j = 1; j <= cnt && 1ll * i * pri[j] <= n; ++j) {
            ispri[i * pri[j]] = false;
            if (i % pri[j] == 0) {
                mu[i * pri[j]] = 0;
                phi[i * pri[j]] = phi[i] * pri[j];
                break;
            }
            mu[i * pri[j]] = -mu[i];
            phi[i * pri[j]] = phi[i] * phi[pri[j]];
        }
    }
    for (int i = 1; i <= n; ++i)
        premu[i] = premu[i - 1] + mu[i],
        prephi[i] = prephi[i - 1] + phi[i];
}

std::unordered_map<int, ll> summu, sumphi;
ll PrePhi(int n) {
    if (n < MAXPRI) return prephi[n];
    if (sumphi.find(n) != sumphi.end()) return sumphi[n];
    ll res = 1ll * n * (n + 1ll) / 2; // 防溢出
    for (ll l = 2, r; l <= n; l = r + 1) {
        r = std::min(n / (n / l), (ll)n);
        res -= 1ll * (r - l + 1) * PrePhi(n / l);
    }
    return sumphi[n] = res; // 记忆化
}
ll PreMu(int n) {
    if (n < MAXPRI) return premu[n];
    if (summu.find(n) != summu.end()) return summu[n];
    ll res = 1ll;
    for (ll l = 2, r; l <= n; l = r + 1) {
        r = std::min(n / (n / l), (ll)n);
        res -= 1ll * (r - l + 1) * PreMu(n / l);
    }
    return summu[n] = res;
}

ll n;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    PreDo();
    int T; cin >> T;
    while(T--) {
        cin >> n;
        cout << PrePhi(n) << ' ' << PreMu(n) << '\n';
    }
    return 0;
}
```

## [P3172 [CQOI2015] 选数](https://www.luogu.com.cn/problem/P3172)

$$
\begin{aligned}
&\ \ \ \ \sum_{i_1 = L}^R \sum_{i_2 = L}^R \cdots \sum_{i_n = L}^R [\gcd(i_1, i_2, \cdots, i_n) = k] \\
&l \leftarrow \left\lceil \frac{L}{k} \right\rceil
r \leftarrow \left\lfloor \frac{R}{k} \right\rfloor \\
&= \sum_{i_1 = l}^r \sum_{i_2 = l}^r \cdots \sum_{i_n = l}^r [\gcd(i_1, i_2, \cdots, i_n) = 1] \\
&= \sum_{i_1 = l}^r \sum_{i_2 = l}^r \cdots \sum_{i_n = l}^r \sum_{d|\gcd(i_1, i_2, \cdots, i_n)} \mu(d) \\
&= \sum_{d = 1}^r \mu(d) \sum_{i_1 = l}^r [d|i_1] \sum_{i_2 = l}^r [d|i_2] \cdots \sum_{i_n = l}^r [d|i_n] \\
& \sum_{i = l}^r [d|i] 为 [l, r] 里 d 的倍数的个数 \\
&= \sum_{d = 1}^r \mu(d) \left(\left\lfloor \frac{r}{d} \right\rfloor - \left\lfloor \frac{l - 1}{d} \right\rfloor \right)^n \\
\end{aligned}
$$

$\mu$ 的部分可以用杜教筛，后面那一部分就数列分块就可以了。注意记忆化和 $l - 1$ 判 0。

## [P4917 天守阁的地板](https://www.luogu.com.cn/problem/P4917)

$$
\begin{aligned}
&\ \ \ \ \prod_{a = 1}^n \prod_{b = 1}^n \frac{\operatorname{lcm}(a, b)}{a} \frac{\operatorname{lcm}(a, b)}{b} \\
&= \prod_{a = 1}^n \prod_{b = 1}^n \frac{\operatorname{lcm}^2(a, b)}{ab} \\
&= \frac{\prod\limits_{a = 1}^n \prod\limits_{b = 1}^n ab}{\prod\limits_{a = 1}^n \prod\limits_{b = 1}^n \gcd^2(a, b)} \\
\end{aligned}
$$

分子：

$$
\begin{aligned}
&\ \ \ \ \prod_{a = 1}^n \prod_{b = 1}^n ab \\
&= \prod_{a = 1}^n a^n n! \\
&= (n!)^n \prod_{a = 1}^n a^n \\
&= (n!)^n (n!)^n = (n!)^{2n} \\
\end{aligned}
$$

分母：

$$
\begin{aligned}
&\ \ \ \ \left( \prod_{a = 1}^n \prod_{b = 1}^n \gcd(a, b) \right)^2 \\ 
&= \left( \prod_{d = 1}^n d^{\sum\limits_{i = 1}^n \sum\limits_{j = 1}^n [\gcd(i, j)=d]} \right)^2 \\ 
&= \left( \prod_{d = 1}^n d^{\sum\limits_{i = 1}^{\lfloor \frac{n}{d} \rfloor} \sum\limits_{j = 1}^{\lfloor \frac{n}{d} \rfloor} \sum\limits_{k|\gcd(i, j)} \mu(k)} \right)^2 \\
&= \left( \prod_{d = 1}^n d^{\sum\limits_{k = 1}^{\lfloor \frac{n}{d} \rfloor} \mu(k) \lfloor \frac{n}{kd} \rfloor^2} \right)^2 \\ 
\end{aligned}
$$

令 $f(n) = \sum\limits_{i = 1}^n \mu(i) \lfloor \frac{n}{i} \rfloor^2$，那么原式等于：

$$
\left( \prod_{d = 1}^n d^{f(\lfloor \frac{n}{d} \rfloor)}\right)^2
$$

指数可以数列分块当场算 + 记忆化，因为只有 d 和 n/d 所以可以数列分块。

## [P2257 YY的GCD](https://www.luogu.com.cn/problem/P2257)

$$
\begin{aligned}
&\ \ \ \ \sum_{k = 1, k \in \mathbb{P}}^{\min(n, m)} \sum_{i = 1}^n \sum_{j = 1}^m [\gcd(i, j) = k] \\
&= \sum_{k = 1, k \in \mathbb{P}}^{\min(n, m)} \sum_{i = 1}^{\lfloor \frac{n}{k} \rfloor} \sum_{j = 1}^{\lfloor \frac{m}{k} \rfloor} \sum_{d|\gcd(i, j)} \mu(d) \\
&= \sum_{k = 1, k \in \mathbb{P}}^{\min(n, m)} \sum_{d = 1}^{\min(\lfloor \frac{n}{k} \rfloor, \lfloor \frac{m}{k} \rfloor)} \mu(d) \left\lfloor \frac{n}{kd} \right\rfloor \left\lfloor \frac{m}{kd} \right\rfloor \\
& T = kd \\
&= \sum_{k = 1, k \in \mathbb{P}}^{\min(n, m)} \sum_{d = 1}^{\min(\lfloor \frac{n}{k} \rfloor, \lfloor \frac{m}{k} \rfloor)} \mu(d) \left\lfloor \frac{n}{T} \right\rfloor \left\lfloor \frac{m}{T} \right\rfloor \\
&= \sum_{T = 1}^{\min(n, m)} \left\lfloor \frac{n}{T} \right\rfloor \left\lfloor \frac{m}{T} \right\rfloor \sum_{k|T, k \in \mathbb{P}} \mu \left( \frac{T}{k} \right) \\
\end{aligned}
$$

令 $f(T) = \sum\limits_{k|T, k \in \mathbb{P}} \mu \left( \frac{T}{k} \right)$，显然这个是可以预处理，并且求前缀和的。

$$
\begin{aligned}
&= \sum_{T = 1}^{\min(n, m)} \left\lfloor \frac{n}{T} \right\rfloor \left\lfloor \frac{m}{T} \right\rfloor f(T) \\
\end{aligned}
$$

数列分块即可

## [P3768 简单的数学题](https://www.luogu.com.cn/problem/P3768)

$$
\begin{aligned}
&\ \ \ \ \sum_{i = 1}^n \sum_{j = 1}^n ij \gcd(i, j) \\
&= \sum_{i = 1}^n \sum_{j = 1}^n ij \sum_{d|\gcd(i, j)} \varphi(d) \\
&= \sum_{d = 1}^n \varphi(d) \sum_{i = 1}^n [d|i] \sum_{j = 1}^n [d|j] ij \\
&= \sum_{d = 1}^n \varphi(d) \sum_{i = 1}^{\lfloor \frac{n}{d} \rfloor} \sum_{j = 1}^{\lfloor \frac{n}{d} \rfloor} id \cdot jd \\
&= \sum_{d = 1}^n \varphi(d) d^2 \left( \sum_{i = 1}^{\lfloor \frac{n}{d} \rfloor} i \right)^2 \\
\end{aligned}
$$

令$f(n) = \varphi(n) n^2$，$h(n) = \frac{n(n + 1)}{2}$

证明：$(\varphi \times Id^2) * Id^2 = Id^3$

$\displaystyle 左 = \sum_{d|n} \varphi(d) d^2 \left( \frac{n}{d} \right)^2 = n^2\sum_{d|n} \varphi(d) = n^3$

令 $g(n) = n^2, S(n) = \sum\limits_{d = 1}^n \varphi(d) d^2 = \sum\limits_{d = 1}^n f(d)$

于是：

$$
\begin{aligned}
g(1)S(n) &= \sum_{i = 1}^n (f*g)(i) - \sum_{i = 2}^n g(i)S\left(\left\lfloor \frac{n}{i} \right\rfloor\right) \\
S(n) &= \sum_{i = 1}^n i^3 - \sum_{i = 2}^n i^2S\left(\left\lfloor \frac{n}{i} \right\rfloor\right) \\
\end{aligned}
$$

注意取模和慢速乘就可以了

```cpp
// 简单的数学题
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
int p, inv2, inv6;
inline ll ModAdd(ll x, ll y) { return (x += y) >= p ? x - p : x; }
inline ll ModSub(ll x, ll y) { return (x -= y) <  0 ? x + p : x; }
inline ll Qpow(ll a, ll b) {
    ll res = 1;
    for (a %= p; b > 0; b >>= 1, a = a * a % p)
        if (b & 1) res = res * a % p;
    return res;
}
inline ll Inv(ll a) { return Qpow(a, p - 2); }
inline ll QMul(ll a, ll b) {
    ll res = 0;
    for (a %= p, b %= p; b > 0; b >>= 1, a = (a << 1) % p)
        if (b & 1) res = (res + a) % p;
    return res;
}
inline ll DengCha(ll n) {
    if (n <= 3e9) return n * (n + 1) % p * inv2 % p;
    return QMul(n, n + 1) * inv2 % p;
}
inline ll PingFangHe(ll n) {
    if (n <= 3e9) return n * (n + 1) % p * (2 * n + 1) % p * inv6 % p;
    return QMul(QMul(n, n + 1), 2 * n + 1) * inv6 % p;
}
inline ll LiFangHe(ll n) { auto tmp = DengCha(n); return tmp * tmp % p; }

const int MAXPRI = 1e7 + 1;
bool ispri[MAXPRI];
int pri[MAXPRI], cnt;
int phi[MAXPRI];
ll f[MAXPRI]; // f(n) = \phi(i) * i^2
ll pref[MAXPRI];
// (phi \times Id^2) * Id^2 = Id^3
void PreDo(int n = MAXPRI - 1) {
    memset(ispri, true, sizeof ispri);
    ispri[0] = ispri[1] = 0;
    phi[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (ispri[i]) {
            pri[++cnt] = i;
            phi[i] = i - 1;
        }
        for (int j = 1; j <= cnt && (ll)i * pri[j] <= n; ++j) {
            ispri[i * pri[j]] = 0;
            if (i % pri[j] == 0) {
                phi[i * pri[j]] = phi[i] * pri[j];
                break;
            }
            phi[i * pri[j]] = phi[i] * phi[pri[j]]; 
        }
    }
    for (int i = 1; i <= n; ++i) {
        f[i] = (ll)phi[i] * i % p * i % p;
        pref[i] = ModAdd(pref[i - 1], f[i]);
    }
}
std::unordered_map<ll, ll> sumf;
ll Pref(ll n) {
    if (n < MAXPRI) return pref[n];
    if (sumf.find(n) != sumf.end()) return sumf[n];
    ll res = LiFangHe(n);
    for (ll l = 2, r; l <= n; l = r + 1) {
        r = std::min(n, n / (n / l));
        auto tmp1 = ModSub(PingFangHe(r), PingFangHe(l - 1));
        res = ModSub(res, tmp1 * Pref(n / l) % p);
    }
    return sumf[n] = res;
}

ll n;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> p >> n;
    PreDo(); inv2 = Inv(2), inv6 = Inv(6);
    ll ans = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = std::min(n, n / (n / l));
        auto tmp1 = DengCha(n / l); tmp1 = tmp1 * tmp1 % p;
        auto tmp2 = ModSub(Pref(r), Pref(l - 1));
        ans = ModAdd(ans, tmp2 * tmp1 % p);
    }
    cout << ans;
    return 0;
}
```
