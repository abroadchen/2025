//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
l0/r0、l1/r1 = 0 串和 1 串的最左/最右索引。
st0/st1 两个 set 分别存 0、1 出现的所有位置（各预插 0 和 n+1 作哨兵，便于找前驱/后继）。
m0 = r0-l0+1、m1 = r1-l1+1 = 0 类、1 类的最左到最右的跨度长度（即把该字符覆盖的范围宽度）
若 l0==inf || l1==inf：串全为同一字符，先手一步可翻成异类 → 先手一步必胜 tokitsukaze。
若 min(m0,m1) <= k：较小那类字符的跨度不超过 k，先手可通过一次覆盖性翻转直接把该类清掉 → 一步必胜 tokitsukaze
d0：把区间 [l,r] 全翻成 0 后，0 类的跨度。
e0：借助 set（lower_bound/upper_bound/前驱后继）计算翻区间时新增/移除的 0 的跨度延伸量。
判断 min(e0, d1) > k || min(e1, d0) > k：若存在某个区间，翻转后没有一类字符跨度能压到 ≤k（即无论后手怎么应对，跨度都无法收敛）→ 局面可被无限拖延 → once again
走完整轮都没触发 once again，说明先手能通过某些操作最终保证胜利（虽非第一步必胜）→ quailty

st0.lower_bound(l)：找第一个 ≥ l 的 0 位置（即区间左端附近的 0）。
*prev(...)：取 lower_bound(l) 的前一个元素 = 区间 [l,r] 左侧、最靠近 l 的那个 0 的位置（前驱）。
-r0 + 前驱位置：原右边界被抹掉，新的最右是"这段从 r0 向左延伸出去到左侧那个 0 的距离"，即把跨度从原来的右端点 r0 向外拉到该左侧 0，得到新增长度
st0.upper_bound(r)：找第一个严格 > r 的 0 位置（区间右端右侧、最靠近的 0，即后继）。
l0 - 后继：原左边界被吞，新最左是该后继 0，跨度为 后继 - ...，延伸量 l0 - 后继
若 r0 > r 且 l > l0——即翻转区间 整个落在原 0 类跨度内部（既没碰右端也没碰左端）——则 0 类的最左最右都保持原样，跨度不变 → e0 不修正（保持为 m0）。这就是 else if 而没有再 else 的原因

e0 = 原跨度 m0
若翻转区间盖住原最右 r0 → 0 类向左延伸，e0 += (左侧前驱0位置) - r0
否则若盖住原最左 l0 → 0 类向右延伸，e0 += l0 - (右侧后继0位置)
否则 → 区间在跨度内部，e0 不变
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+5;
constexpr ll inf = 1e18;
ll n, k, l0, l1, r0, r1, a[N], m0, m1;
set<ll> st0, st1;
char t;
int main() {
    fast;
    cin >> n >> k; l0 = l1 = inf, r0 = r1 = -inf;
    st0.insert(0), st1.insert(0), st0.insert(n+1), st1.insert(n+1);
    rep(i,n) cin >> t, a[i] = t - '0';
    for (ll i = 1; i <= n; i++) {
        if (a[i]) l1 = min(l1,i), r1 = max(r1,i), st1.insert(i);
        else l0 = min(l0,i), r0 = max(r0,i), st0.insert(i);
    }
    m0 = r0-l0+1, m1 = r1-l1+1;
    if (l0 == inf || l1 == inf || min(m0,m1) <= k) cout << "tokitsukaze\n", exit(0);
    for (ll i = 1, l, r, d0, d1, e0, e1; i <= n-k+1; i++) {
        l = i, r = i+k-1; d0 = max(r0,r)-min(l,l0)+1;
        d1 = max(r1,r)-min(l,l1)+1; e0 = m0, e1 = m1;
        if (r0 <= r) e0 += -r0 + *prev(st0.lower_bound(l));
        else if (l <= l0) e0 += l0 - *st0.upper_bound(r);
        if (r1 <= r) e1 += -r1 + *prev(st1.lower_bound(l));
        else if (l <= l1) e1 += l1 - *st1.upper_bound(r);
        if (min(e0,d1) > k || min(e1,d0) > k) cout << "once again\n", exit(0);
    }
    cout << "quailty\n";
    return 0;
}