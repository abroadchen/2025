//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
a[i]：第一段的到达时间（有 n 个班次，从某地出发）。
ta：第一段航行/乘车所需时间，a[i]+ta 是抵达换乘点的时间。
b[i]：第二段的发车时间（有 m 个班次）。
tb：第二段所需时间。
k：可以取消/跳过最多 k 个班次（用于拖延，让前面的班次晚点以扩大等待窗口）。
目标是：在最多取消 k 个班次的情况下，让最终到达时间最晚，输出这个最晚到达时间；无法到达则输出 -1
如果 k >= n，那可以把第一段所有班次都取消，显然无法完成（第一期无班次可用）→ 输出 -1
外层枚举 i（1 到 k+1）‍：代表"第一段选第 i 班，前面 i-1 班被取消"。因为最多取消 k 趟，所以 i 最多取到 k+1（也不能超过 n）。
x = i-1：第一段已消耗的取消次数。
p = lower_bound(b, b+m, a[i]+ta)：第一段第 i 班到站时间是 a[i]+ta，在第二段里二分找第一个不早于该到站时刻的发车班次（lower_bound 找 ≥ 该值的第一个）。这是换乘必须等到的第一班。
无解判断②：如果 p > m，说明第二段里没有任何班次能在第一班到站后发出 → 无解，输出 -1。
res = k - x：剩余还能取消的班次数。
无解判断③：p + res > m，说明第二段把剩余额度都用上也选不出一班能坐的（越过了第二段最后一班）→ 无解，输出 -1。
p += res：把第二段也往后顺延 res 班——这是贪心的核心：为了把最终到达时间拖到最晚，取消第二段的前 res 班次，坐第 p+res 班。
更新 ans = max(ans, b[p]+tb)：这一方案的最终到达时间 = 第二段那班的发车时间 + tb
在所有可行方案里取最晚到达时间
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 2e5+10;
int n, m, ta, tb, k, a[N], b[N], ans;
int main() {
    fast;
    cin >> n >> m >> ta >> tb >> k;
    rep(i,n) cin >> a[i];
    rep(i,m) cin >> b[i];
    if (k >= n) { cout << -1 << '\n'; return 0; }
    rep(i,min(k+1,n)) {
        int x = i-1, p = lower_bound(b+1,b+1+m,a[i]+ta)-b;
        if (p > m) { cout << -1 << '\n'; return 0; }
        int res = k - x;
        if (p + res > m) { cout << -1 << '\n'; return 0; }
        p += res;
        ans = max(ans, b[p]+tb);
    }
    cout << ans << '\n';
    return 0;
}