//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
先检查 a 和 b 的元素多重集是否完全相同（每个值出现次数一致）。若不相等，一定无法转换，直接 NO。
q[v] 存值 v 在 a 中所有出现位置，队列按位置升序（因为 push 顺序即从左到右）。
对 b 的每个位置 i，g[i] = 值 b[i] 在 a 未使用过的最小位置，并从队列弹出。
初始线段树每点存 a[i]。
顺序处理 b 的每个位置 i（实际就是 b 的匹配序列 g[i]）：
查询 [1, g[i]] 的最小值（排除已用位置 inf）。
要求区间 [1,g[i]] 内不能有比 a[g[i]] 更小的未使用值（即最小值必须等于 a[g[i]]），否则无法通过"把最小值提到前面"的操作实现，判 NO。
处理完把 g[i] 设为 inf，表示该位置已固定使用
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 3e5+10, inf = 1e9;

struct sgt { int mn, l, r; } tr[N<<2];
void push_up(int p) { tr[p].mn = min(tr[p<<1].mn, tr[p<<1|1].mn); }

int a[N];
void build(int p, int l, int r) {
    tr[p].l = l, tr[p].r = r;
    if (l == r) { tr[p].mn = a[l]; return; }
    int mid = (l + r) >> 1;
    build(p<<1, l, mid); build(p<<1|1, mid+1, r);
    push_up(p);
}
int qry(int p, int l, int r) {
    if (tr[p].l >= l && tr[p].r <= r) return tr[p].mn;
    int mid = (tr[p].l+tr[p].r)>>1, mn = inf;
    if (l <= mid) mn = min(mn,qry(p<<1,l,r));
    if (r > mid) mn = min(mn,qry(p<<1|1,l,r));
    return mn;
}
void upd(int p, int x, int k) {
    if (tr[p].l == tr[p].r) { tr[p].mn = k; return; }
    int mid = (tr[p].l+tr[p].r)>>1;
    if (x <= mid) upd(p<<1,x,k); else upd(p<<1|1,x,k);
    push_up(p);
}

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n, ta[N], tb[N], b[N], g[N];
queue<int> q[N];
int main() {
    fast;
    int T = rd();
    while (T--) {
        n = rd();
        rep(i,n) ta[i] = tb[i] = 0;
        rep(i,n) { a[i] = rd(); ta[a[i]]++; }
        rep(i,n) { b[i] = rd(); tb[b[i]]++; }
        int flg = 1;
        rep(i,n) if (ta[i] != tb[i]) { flg = 0; break; }
        if (!flg) { cout << "NO\n"; continue; }
        rep(i,n) q[a[i]].push(i);
        rep(i,n) g[i] = q[b[i]].front(), q[b[i]].pop();
        build(1,1,n);
        rep(i,n) {
            if (qry(1,1,g[i]) != a[g[i]]) { flg = 0; break; }
            upd(1,g[i],inf);
        }
        if (!flg) cout << "NO\n"; else cout << "YES\n";
    }
    return 0;
}