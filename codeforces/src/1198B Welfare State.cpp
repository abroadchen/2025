//
// Created by Psy.C on 2026/12/26.
//

/**
真正学会的起点..
l, r：区间左右端点。
mn：该区间的最小值。
lz：懒标记（lazy tag），记录本区间被"抬升到的值"。
hs（has-lazy）：标记该区间是否挂着懒标记
叶子存初值，非叶子存区间最小值。
chmax 更新是"单调的"，值只会涨不会跌。所以只有最小值 < 目标值的子区间才真正需要被抬升；已经 ≥ x 的不用碰
标准单点修改，改到叶子后向上 min 合并。
剪枝优化：如果当前区间 mn > x，说明整个区间所有值都 ≥ x，没有任何点需要抬升，可以整块跳过 → 这是它高效的原因。
完全覆盖时：若 mn < x，则把整块最小值抬到 x 并挂懒标记（hs=1）。
因为 chmax 单调（值只升不降），懒标记可以一直向下累积，不用恢复过去的值。
第 4 个条件 if (r < tr[pos].l || tr[pos].r < l) return; 中变量名写成了 r 和 l，会与参数同名冲突。正确应写作 if (r < tr[pos].l || tr[pos].r < l) return;（或类似），即"当前查询区间与节点区间不相交则返回"。
标准单点查询，查询时下传懒标记，确保返回到真实值。
op=1：位置 x 改成 y。
op=2：整个 [1,n] 上做 chmax(x)（即所有小于 x 的都抬到 x）。
最后把每个位置的值输出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 1e6+10, inf = 0x7fffffff;
struct node { int l, r, lz, mn; bool hs; } tr[N<<2];

int a[N];
void build(int pos, int l, int r) {
    tr[pos].l = l; tr[pos].r = r;
    if (l == r) { tr[pos].mn = a[l]; return; }
    int mid = (l + r) >> 1;
    build(pos<<1, l, mid); build(pos<<1|1, mid+1, r);
    tr[pos].mn = min(tr[pos<<1].mn, tr[pos<<1|1].mn);
}
void push_down(int pos) {
    if (!tr[pos].hs) return;
    if (tr[pos<<1].mn < tr[pos].lz) {
        tr[pos<<1].mn = tr[pos].lz; tr[pos<<1].lz = tr[pos].lz;
        tr[pos<<1].hs = 1;
    }
    if (tr[pos<<1|1].mn < tr[pos].lz) {
        tr[pos<<1|1].mn = tr[pos].lz; tr[pos<<1|1].lz = tr[pos].lz;
        tr[pos<<1|1].hs = 1;
    }
    tr[pos].lz = 0; tr[pos].hs = 0;
}
void upd(int pos, int dot, int x) {
    if (dot < tr[pos].l || tr[pos].r < dot) return;
    if (tr[pos].l == tr[pos].r) { tr[pos].mn = x; return; }
    push_down(pos);
    upd(pos<<1,dot,x); upd(pos<<1|1,dot,x);
    tr[pos].mn = min(tr[pos<<1].mn, tr[pos<<1|1].mn);
}
void upd2(int pos, int l, int r, int x) {
    if (l <= tr[pos].l && tr[pos].r <= r) {
        if (x > tr[pos].mn) { tr[pos].mn = x; tr[pos].lz = x; tr[pos].hs = 1; }
        return;
    }
    if (tr[pos].mn > x) return;
    if (r < tr[pos].l || tr[pos].r < l) return;
    push_down(pos);
    upd2(pos<<1,l,r,x); upd2(pos<<1|1,l,r,x);
}
int ask(int pos, int dot) {
    if (dot < tr[pos].l || tr[pos].r < dot) return inf;
    if (tr[pos].l == tr[pos].r) return tr[pos].mn;
    push_down(pos);
    return min(ask(pos<<1,dot), ask(pos<<1|1,dot));
}

int n, q;
int main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i];
    build(1,1,n);
    cin >> q;
    while (q--) {
        int op, x, y; cin >> op;
        if (op == 1) { cin >> x >> y; upd(1,x,y); }
        else { cin >> x; upd2(1,1,n,x); }
    }
    rep(i,n) cout << ask(1,i) << ' ';
    return 0;
}