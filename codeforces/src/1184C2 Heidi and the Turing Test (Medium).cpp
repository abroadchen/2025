//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
X = x+y+M, Y = x-y+M：把每个点旋转 45° 并平移，保证坐标为正（加 M 偏移），方便直接用下标做线段树/区间。
mx 记录最大 X。
原本"曼哈顿距离 ≤ rad 的菱形"包含点的问题，现在变成"覆盖一个边长为 2rad 的正方形窗口内最多几个点"
标准线段树，支持两种操作:
upd(l,r,c)：区间 [l,r] 整体加 c（lazy 标记 add）。
qry(l,r)：返回区间 [l,r] 的最大值。
spread 是推送 lazy 标记。区间范围是 1..M<<1（因为 Y 也做了平移，需要双倍宽度）
按 X 排序后，用两个指针 l,r 滑动窗口，维护所有 X ∈ [i-rad, i+rad] 的点（即在这个 X 宽度 ±rad 的竖条带内的点）。
对每个进入/离开窗口的点，在它的 Y 区间 [Y-rad, Y+rad] 上做区间 +1 / -1（因为正方形在 X、Y 方向宽度都是 2rad）。
每步取整个线段树的最大值 qry，即当前 X 窗口下某个 Y 位置被最多多少个点的正方形覆盖——这就是一次最佳放置能覆盖的点数。
注意这个扫描外层是 for (i = a[1].first; i <= mx; i++)，是以 X 坐标(旋转后)为轴逐列扫描的
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ii pair<int,int>
using namespace std;

constexpr int N = 3e5+5, M = 2e6+5e3, inf = 0x3f3f3f3f;

struct sgt {
    struct node { int l, r, add, mx; } st[M<<3];
    void build(int p, int l, int r) {
        st[p].l = l; st[p].r = r;
        if (l == r) return;
        int mid = (l + r) >> 1;
        build(p<<1, l, mid); build(p<<1|1, mid+1, r);
        st[p].mx = max(st[p<<1].mx, st[p<<1|1].mx);
    }
    void spread(int p) {
        st[p<<1].add += st[p].add; st[p<<1|1].add += st[p].add;
        st[p<<1].mx += st[p].add; st[p<<1|1].mx += st[p].add;
        st[p].add = 0;
    }
    void upd(int p, int l, int r, int c) {
        if (l <= st[p].l && st[p].r <= r) { st[p].add += c; st[p].mx += c; return; }
        spread(p);
        int mid = (st[p].l + st[p].r) >> 1;
        if (l <= mid) upd(p<<1,l,r,c);
        if (r > mid) upd(p<<1|1,l,r,c);
        st[p].mx = max(st[p<<1].mx, st[p<<1|1].mx);
    }
    int qry(int p, int l, int r) {
        if (l <= st[p].l && st[p].r <= r) return st[p].mx;
        spread(p);
        int mid = (st[p].l + st[p].r) >> 1, ans = -inf;
        if (l <= mid) ans = qry(p<<1,l,r);
        if (r > mid) ans = max(ans,qry(p<<1|1,l,r));
        return ans;
    }
} tr;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n, rad, mx, ans = 1;
ii a[N];
int main() {
    fast;
    n = rd(), rad = rd();
    for (int i = 1; i <= n; i++) {
        int x = rd(), y = rd(); a[i].first = x + y + M; a[i].second = x - y + M;
        mx = max(mx, a[i].first);
    }
    sort(a+1,a+1+n); tr.build(1,1,M<<1);
    int l = 1, r = 1;
    for (int i = a[1].first; i <= mx; i++) {
        while (r <= n && a[r].first <= i+rad) {//右端窗口扩展
            tr.upd(1,a[r].second-rad,a[r].second+rad,1);
            r++;
        }
        while (l <= n && a[l].first < i-rad) {//左端窗口收缩
            tr.upd(1,a[l].second-rad,a[l].second+rad,-1);
            l++;
        }
        ans = max(ans, tr.qry(1,1,M<<1));
    }
    cout << ans << '\n';
    return 0;
}