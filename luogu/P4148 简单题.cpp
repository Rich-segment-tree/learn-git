#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
const double ALPHA = 0.75;
const int MAXN = 2e5 + 5, K = 2;
struct Node {
    int lson, rson; // 左右儿子
    int sum, sz; // 子树权值和和子树大小
    int mn[K], mx[K]; // 树所覆盖的“边界框”的最小/最大坐标
    int d[K], val; // 存储点的坐标和权值
} t[MAXN];
#define ls (t[rt].lson)
#define rs (t[rt].rson)
int n, root;
int cnt; // 动态开点计数器
int q[K][2]; // 待查询矩形
int num; // 拍平重构时，收集到的待重构节点数量
int h[MAXN]; // 重构时使用的“垃圾桶”数组，用于存放需要重新建树的节点下标
void PushUp(int rt) {
    t[rt].sz = t[ls].sz + t[rs].sz + 1;
    t[rt].sum = t[ls].sum + t[rs].sum + t[rt].val;
    for (int i = 0; i < K; ++i) {
        if (ls)
        	t[rt].mx[i] = std::max(t[rt].mx[i], t[ls].mx[i]), 
			t[rt].mn[i] = std::min(t[rt].mn[i], t[ls].mn[i]);
        if (rs)
       		t[rt].mx[i] = std::max(t[rt].mx[i], t[rs].mx[i]), 
			t[rt].mn[i] = std::min(t[rt].mn[i], t[rs].mn[i]);
    }
}
void BuildTree(int &rt, int l, int r, int k) {
    if (l > r) { rt = 0; return; }
    int mid = (l + r) >> 1;
    std::nth_element(h + l, h + mid, h + r + 1, 
    [&](const int &a, const int &b) {
        return t[a].d[k] < t[b].d[k];
    });
    rt = h[mid];
    t[rt].sum = t[rt].val;
    for (int i = 0; i < K; ++i)
        t[rt].mx[i] = t[rt].mn[i] = t[rt].d[i];
    BuildTree(ls, l, mid - 1, (k + 1) % K);
    BuildTree(rs, mid + 1, r, (k + 1) % K);
    PushUp(rt);
}
void Erase(int &rt) {
    if (!rt) return;
    h[++num] = rt;
    Erase(ls), Erase(rs);
    rt = 0;
}
void Rebuild(int &rt, int k) {
    Erase(rt);
    BuildTree(rt, 1, num, k);
}
void Insert(int &rt, int k, Node &nt) {
    if (!rt) {
        rt = ++cnt;
        t[rt] = nt;
        return;
    }
    if (t[ls].sz > t[rt].sz * ALPHA || t[rs].sz > t[rt].sz * ALPHA) {
        h[num = 1] = ++cnt;
        t[cnt] = nt;
        Rebuild(rt, k);
        return;
    }
    else if (nt.d[k] < t[rt].d[k]) Insert(ls, (k + 1) % K, nt);
    else Insert(rs, (k + 1) % K, nt);
    PushUp(rt);
}
bool CheckRange(int rt) { // 检查是否被完全包含
    if (!rt) return false;
    for (int i = 0; i < K; ++i)
        if (!(q[i][0] <= t[rt].mn[i] && t[rt].mx[i] <= q[i][1]))
            return false;
    return true;
}
bool CheckPoint(int rt) { // 检查这个点是否被涵盖
    if (!rt) return false;
    for (int i = 0; i < K; ++i)
        if (!(q[i][0] <= t[rt].d[i] && t[rt].d[i] <= q[i][1]))
            return false;
    return true;
}
bool Check(int rt) { // 检查是否有交集
    if (!rt) return false;
    for (int i = 0; i < K; ++i)
        if (q[i][1] < t[rt].mn[i] || q[i][0] > t[rt].mx[i])
            return false;
    return true;
}
int Query(int rt) {
    if (!rt) return 0;
    if (CheckRange(rt)) return t[rt].sum;
    int res = 0;
    if (CheckPoint(rt)) res += t[rt].val;
    if (Check(ls)) res += Query(ls);
    if (Check(rs)) res += Query(rs);
    return res;
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n;
    int ans = 0;
    while (true) {
        int op; cin >> op;
        if (op == 1) {
            Node nt;
            for (int i = 0; i < K; ++i) {
                cin >> nt.d[i];
                nt.d[i] ^= ans;
                nt.mx[i] = nt.mn[i] = nt.d[i];
            }
            cin >> nt.val; nt.val ^= ans;
            nt.sum = nt.val;
            nt.sz = 1;
            nt.lson = nt.rson = 0;
            Insert(root, 0, nt);
        }
        if (op == 2) {
            for (int j = 0; j < 2; ++j) {
                for (int i = 0; i < K; ++i) {
                    cin >> q[i][j];
                    q[i][j] ^= ans;
                }
            }
            for (int i = 0; i < K; ++i)
                if (q[i][0] > q[i][1])
                    std::swap(q[i][0], q[i][1]);
            ans = Query(root);
            cout << ans << '\n';
        }
        if (op == 3) break;
    }
    return 0;
}