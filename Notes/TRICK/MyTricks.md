[TOC]

# 曼哈顿与切比雪夫

给两个点 $(x_i, y_i), (x_j, y_j)$。

**曼哈顿**：$|x_i - x_j| + |y_i - y_j|$。

**切比雪夫**：$\max(|x_i - x_j|, |y_i - y_j|)$。

## 曼哈顿转切比雪夫

曼哈顿暴力拆开：

$\max(x_i - x_j + y_i - y_j, -x_i + x_j + y_i - y_j, x_i - x_j - y_i + y_j, -x_i + x_j - y_i + y_j)$。

令 $u_i = x_i + y_i, v_i = x_i - y_i$。

上式成了 $\max(u_i - u_j, -v_i + v_j, v_i - v_j, -u_i + u_j)$。

也就是 $\max(|u_i - u_j|,|v_i - v_j|)$

## 切比雪夫转曼哈顿

把上面反过来：

$
\begin{aligned}
&\ \ \ \ \max(|x_i - x_j|, |y_i - y_j|) \\
&= \max(x_i - x_j, -x_i + x_j, y_i - y_j, -y_i + y_j) \\
& 令\ u_i =  \frac{x_i + y_i}{2}, v_i = \frac{x_i - y_i}{2} \\
&= \max(u_i + v_i - (u_j + v_j), -(u_i + v_i) + u_j + v_j, u_i - v_i - (u_j - v_j), -(u_i - v_i) + u_j - v_j) \\
&= \max(u_i - u_j + v_i - v_j, -u_i + u_j - v_i + v_j, u_i - u_j - v_i + v_j, -u_i  + u_j + v_i - v_j) \\
&= |u_i - u_j| + |v_i - v_j|
\end{aligned}
$

# 中位数

如果制定中位数问修改后得到他的代价，比如三个数的中位数，他只考虑当前值和预期中位数值的相对大小。那么可以分成 小于 mid 等于 mid 大于 mid 三种情况。分讨或 dp 就行。

# 多源 Bfs

把多个源点**同时加入队列**，当节点首次被访问的时候记录的是节点到多个最近源点的最短距离。这样可以代替这几个源点一个一个跑 bfs 的~~惨痛~~
