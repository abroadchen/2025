//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
标准树状数组：add 单点加，qry(x) 求前缀和 [1..x]。
排序后：先按 y 从大到小，y 相同按 x 从小到大。
收集所有 x，排序去重，用 lower_bound 把每个 a[i].x 离散化成 1..k 的排名。
再按上述 y 降序 + x 升序排序
同 y 分组成批处理：遇到 y 相同的连续段，先把每个 x 加进树状数组（用 vis 去重防重复加），遇到 y 变化（最后一项）进入结算。
结算阶段：对这一组 [lst..i] 中每个元素：
取 cur = a[j].x；
l = a[j-1].x，若 a[j-1] 属于上一组（y 不同）则把 l 置 0，即"本组无左边界限制"；
L = qry(cur) - qry(l) = 树状数组里 位置在 (l, cur] 范围内的已出现 x 数量；
R = qry(r) - qry(cur-1) = 位置在 [cur, r] 的已出现 x 数量；
ans += L*R 累加。
本质：对每个点，统计"已加入树状数组（即已处理过的 y 更大/相等）的 x"里，小于等于它左右的点数组合 L*R，累加作为它的贡献。这是经典的"求前一位/后一位范围内点数之积"的计数手法
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define int long long
using namespace std;

constexpr int N = 2e5+5;

int low_bit(int x) { return x & (-x); }

int n, tr[N];
void add(int x, int k) { while (x <= n) tr[x] += k, x = x + low_bit(x); }
int qry(int x) {
    int sum = 0;
    while (x) sum += tr[x], x = x - low_bit(x);
    return sum;
}

struct node {
    int x, y;
    bool operator<(const node &o) const {
        if (y != o.y) return y > o.y;
        return x < o.x;
    }
} a[N];

vector<int> v;
int vis[N];
signed main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i].x >> a[i].y, v.push_back(a[i].x);
    ranges::sort(v); v.erase(ranges::unique(v).begin(), v.end());
    rep(i,n) a[i].x = ranges::lower_bound(v, a[i].x) - v.begin() + 1;
    sort(a+1,a+n+1);
    int ans = 0, lst = 1;
    rep(i,n) {
        if (a[i].y == a[i+1].y && i < n) {
            if (!vis[a[i].x]) { add(a[i].x,1); vis[a[i].x] = 1; }
            continue;
        }
        if (!vis[a[i].x]) add(a[i].x,1), vis[a[i].x] = 1;
        for (int j = lst; j <= i; ++j) {
            int cur = a[j].x, l = a[j-1].x, r = n;
            if (a[j-1].y != a[j].y) l = 0;
            int L = qry(cur)-qry(l), R = qry(r) - qry(cur-1);
            ans = ans + R*L;
        }
        lst = i+1;
    }
    cout << ans << '\n';
    return 0;
}