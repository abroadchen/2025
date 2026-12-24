//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
D：竖直段（记为集合 A/竖线集合）。
h1 和 h2：同一组水平段的两份拷贝，分别按 l（左端）和 r（右端）排序，用于扫描线双指针
坐标统一 +M（M=5001）平移为正，避免负数（树状数组下标）。
a==c → 竖直线 D；否则 → 水平线 h1/h2。
m 记录最大 y，作为树状数组规模
处理竖直线 D[i] 时，树状数组 T 存的是所有"与当前竖线 x 有交叠"的水平线（l <= x <= r 范围内的水平线，按它们的 y 高度 h 计数）。

第一个 while：把 l 端 <= D[i].x 的横线加进来（这些横线可能跟当前竖线相交）。
第二个 while：把 r 端 < D[i].x 的横线移除（这些横线已经完全在当前竖线左边，不再相交）
对固定的 D[i]，再枚举右竖线 D[j]（j>i）：

推移右指针 r：把右端 < D[j].x 的水平线从 BIT 删除（因为它们不可能同时跨过 D[i] 和 D[j] 两条竖线）。注意这里只在横线左端 ≤ D[i].x 时才删（否则它本就不在 BIT 里）——这在滑动窗口时避免重复删除。
D[i].x == D[j].x：两条竖线 x 相同，跳过（同一竖线，不构成矩形对）。
纵坐标交集：L=max(l_i,l_j), R=min(r_i,r_j)，若 L>=R 则两竖线纵向不重叠，跳过。
数中间横线：p = T.ask(R) - T.ask(L-1) - 1：
ask(R)-ask(L-1) = 纵坐标落在 [L,R] 之间、且跨越当前竖线的活跃水平线条数；
-1 = 去掉作为"x 横轴的边界"那条（或抵消某条重复计数的线）。
p = 能与这两条竖线构成矩形的水平线条数。
答案统计：若有 p 条横线都横跨这两条竖线，则任选两条横线都构成一个矩形 → 组合数 C(p,2) = p*(p+1)/2 - p = p(p-1)/2？稍等，看代码是 p*(p+1)/2。
C(p,2)=p(p-1)/2，但代码写的是 p*(p+1)/2，且 p 已经 -1 过了。这意味着 p 实际含义是"横线对数"或"间隙数"：若与两竖线相交的横线有 m 条，则 p = m-1（除去一条边界基准线），能构成的矩形对数为 C(m,2) = m(m-1)/2 = (p+1)p/2 = p(p+1)/2
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e4+5, M = 5001;
struct sl {// 竖直线段: x 固定, [l,r]
    int x, l, r;
    bool operator<(const sl &o) const {
        return x != o.x ? x < o.x : l < o.l;
    }
} D[N];
//水平线段: y 固定 h, [l,r] 横坐标区间
struct hl { int h, l, r; } h1[N], h2[N];//h1 按 l 升序, h2 按 r 升序
bool cmp(hl &a, hl &b) { return a.l != b.l ? a.l < b.l : a.r < b.r; }
bool cmp2(hl &a, hl &b) { return a.r != b.r ? a.r < b.r : a.l < b.l; }

int m;
struct BIT {
    int t[N];
    void init() { memset(t,0,sizeof(t)); }
    void add(int x, int v) { while (x <= m) t[x] += v, x += x&-x; }
    int ask(int x) {
        int res = 0;
        while (x) res += t[x], x -= x&-x;
        return res;
    }
} T;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n, a, b, c, d, cnt, tot;
ll ans;
int main() {
    fast;
    n = rd();
    rep(i,n) {
        a = rd()+M, b = rd()+M, c = rd()+M, d = rd()+M;
        m = max(m,max(b,d));
        if (a == c) {
            if (b > d) swap(b,d);
            D[++cnt] = {a,b,d};
        } else {
            if (a > c) swap(a,c);
            h1[++tot] = {b,a,c}; h2[tot] = h1[tot];
        }
    }
    sort(D+1,D+cnt+1); sort(h1+1,h1+tot+1,cmp);
    sort(h2+1,h2+tot+1,cmp2);
    rep(i,cnt) {
        int l = 1, r = 1;
        while (l <= tot && h1[l].l <= D[i].x) T.add(h1[l].h,1), l++;
        while (r <= tot && h2[r].r < D[i].x) T.add(h2[r].h,-1), r++;
        for (int j = i+1; j <= cnt; j++) {
            while (r <= tot && h2[r].r < D[j].x) {
                if (h2[r].l <= D[i].x) T.add(h2[r].h,-1);
                r++;
            }
            if (D[i].x == D[j].x) continue;
            int L = max(D[i].l,D[j].l), R = min(D[i].r,D[j].r);
            if (L >= R) continue;
            int p = T.ask(R)-T.ask(L-1)-1;
            if (p <= 0) continue;
            ans += 1ll*p*(p+1)/2;
        }
        while (r <= tot) {
            if (h2[r].l <= D[i].x) T.add(h2[r].h,-1);
            r++;
        }
    }
    cout << ans << '\n';
    return 0;
}