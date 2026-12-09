//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
c[]：商品价格；s[]：前缀和；f[]：背包 DP；a[]：优惠券（x=门槛件数，y=免单件数）
读入 n 件商品和价格，降序排序。
rep(i,n-k) c[i]=0：把非最贵的 n-k 件清零（买的话只需要最贵的 k 件；这里前 n-k 件是便宜的 → 变 0，保留下来的 1..k 是最贵的）。
重新降序排（把 0 移到后面），取前 k 个最贵件。
前缀和 s[i] = 最贵 i 件的总价（注意这里实际是最贵的[因为排序后前k个大]，用于计算第 j 件的代价）
读入优惠券，并按 x（门槛）排序
按 x-y 升序（差别越小越先），同则按 x 升序。这是为了让状态转移顺序合理
f[j] = 用优惠券后，买到 j 件时的最小花费。
初始化 f[0]=0，其余 inf。
对每个 j（1..k）、每个优惠券 i：若 j≥x，则可以用该券——用前 j-x 件的花费 f[j-x]，加上新买的这 x 件中，由于该券可免最便宜 y 件，实际代价为 s[j-y] - s[j-x]。
这里 s[t] 表示前 t 件（最贵t件）的价格前缀和，s[j-y]-s[j-x] 是区间 [j-x, j-y] 件（因券免最便宜y件）的价差。
取 min
若享用优惠买了 i 件（0≤i≤k），剩下 k-i 件按原价买，总花费 = f[i] + (s[k]-s[i])。
遍历所有 i 取最小值即为买 k 件的最小花费
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define int long long
using namespace std;

constexpr int N = 2e5+5, M = 2005, inf = 1e18;

struct node { int x, y; } a[N*3];
int cmp(node x, node y) {
    if (x.x - x.y == y.x - y.y) return x.x < y.x;
    return x.x - x.y < y.x - y.y;
}
int cmp2(int x, int y) { return x > y; }

int n, m, k, c[N], s[N], f[M];
signed main() {
    fast;
    cin >> n >> m >> k;
    rep(i,n) cin >> c[i];
    sort(c+1,c+1+n,cmp2);
    rep(i,n-k) c[i] = 0;
    sort(c+1,c+1+n,cmp2);
    rep(i,k) s[i] = s[i-1] + c[i];
    rep(i,m) cin >> a[i].x >> a[i].y;
    sort(a+1,a+1+m,cmp);
    memset(f,0x3f,sizeof f); f[0] = 0;
    rep(j,k) rep(i,m) if (j >= a[i].x) f[j] = min(f[j],f[j-a[i].x]+s[j-a[i].y]-s[j-a[i].x]);
    int ans = inf;
    for (int i = 0; i <= k; i++) ans = min(ans, f[i]+s[k]-s[i]);
    cout << ans;
    return 0;
}