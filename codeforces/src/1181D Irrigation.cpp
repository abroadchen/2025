//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
每种物品一个 node，w 是个数、id 是编号，按 w 升序排序。
主席树 HJT：可持久化权值线段树，upd 在建树时插入 a[i].id（编号）并计数 +1。它维护的是某个 w 前缀范围内出现的编号集合。rt[i] 是插入前 i 种物品（排序后）的版本根。
qry(lst, z, l, r, x) 是典型的主席树查询：求区间前缀版本之差里的第 x 小（按编号值）‍。因为单调递增，编号小的权重小，所以"第 x 小"能定位出是哪一种物品
读入并将权重统计进 a[t].w
前 n 个是用户实际给的输入，每种物品数量的计数 w 已经给出。
非递减地"模拟无穷扩张"：
题目本质：物品按输入顺序出现，从第 n+1 个开始，每种物品会再依次重复补足，直到某一种用完就切换。这种做法让"第 k 大的出现顺序"变成：先按 w 升序遍历物品，每段的长度 = w，段内编号从小到大。
由于 w 各不相同且编号增列，可以想到：每种物品实际占据的位置数，会随累计而线性增长。这就是下面 c[] 的意义
这里 c[i] = a[i].w * i - p[i] 是一个"归一化的累计偏移"，表示"前 i 种物品全部计数后，总共超出第 i 种物品数量的净距离"。它的作用：因为每种物品排序后按 w 增长，前 i 种物品的出现次数 p[i] 中，最大的是 a[i].w（升序第 i 个）‍，所以 a[i].w * i - p[i] 衡量"前 i 种物品比单纯第 i 大的物品的第 i 份多出来多少"。
这套正是"第 k 个物品属于哪个种类"可以用前缀累加 + 二分确定段的核心
k -= n：总计数扣除掉前 n 个真实数列已消耗的位置。
x = lower_bound(c,k) - c - 1：在 c[] 里二分出第一个 c[i] >= k 的位置，减 1 得 x = 物品所落"段"的编号。c[x] 是段前累计的值。
k -= c[x]：剩余段内相对位移。
k %= x：对段长（=x 种物品）取模，得段内的序号（因为每种物品各出现、段内按编号递增）。if(!k) k=x 处理整除边界。
tr.qry(rt[0], rt[x], 1, m, k)：用主席树在"排序后第 x 种物品所在的编号集合"里取第 k 小 → 返回物品编号
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define mid ((l+r)>>1)
#define int long long
using namespace std;

constexpr int N = 5e5+5;

struct node {
    int id, w;
    friend bool operator<(const node &x, const node &y) { return x.w < y.w; }
} a[N];

int cnt, ls[N<<5], rs[N<<5], sum[N<<5];
struct HJT {
    void upd(int &p, int l, int r, int x, int val) {
        ++cnt;
        ls[cnt] = ls[p], rs[cnt] = rs[p], sum[cnt] = sum[p]+val;
        p = cnt;
        if (l == r) return;
        if (x <= mid) upd(ls[p],l,mid,x,val);
        else upd(rs[p],mid+1,r,x,val);
    }
    int qry(int lst, int z, int l, int r, int x) {
        if (l == r) return l;
        if (x <= sum[ls[z]]-sum[ls[lst]]) return qry(ls[lst],ls[z],l,mid,x);
        return qry(rs[lst],rs[z],mid+1,r,x-sum[ls[z]]+sum[ls[lst]]);
    }
} tr;

int n, m, q, rt[N], p[N], c[N];
signed main() {
    fast;
    cin >> n >> m >> q;
    rep(i,n) { int t; cin >> t; ++a[t].w; }
    rep(i,m) a[i].id = i;
    sort(a+1,a+m+1);
    rep(i,m) rt[i] = rt[i-1], tr.upd(rt[i],1,m,a[i].id,1);
    rep(i,m) p[i] = p[i-1] + a[i].w;
    rep(i,m) c[i] = a[i].w*i - p[i];
    rep(i,q) {
        int k; cin >> k; k -= n;
        int x = lower_bound(c+1,c+m+1,k)-c-1; k -= c[x], k %= x;
        if (!k) k = x;
        cout << tr.qry(rt[0],rt[x],1,m,k) << '\n';
    }
    return 0;
}