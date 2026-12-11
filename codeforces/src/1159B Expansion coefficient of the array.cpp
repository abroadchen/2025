//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..

(1, n)	两端点直接配对
(i, n)，i=2..n-1	中间每个 i 与 n 配对
(i, 1)，i=2..n-1	中间每个 i 与 1 配对
(n, 1)	两端点再算一次（与第一条重复，冗余保护）
对每一对求 min(a[p1], a[p2]) / |p1-p2|，取全局最小值
一段路程中关键是最短板/最弱位置，再用间距归一化得到"单位距离的代价/步长"。整体取最小，即找全局最省的跳跃方案。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

constexpr int N = 3e5+5;
int n, a[N];
signed main() {
    fast;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    int ans = INT_MAX;
    ans = min(ans, min(a[1],a[n])/abs(1-n));
    for (int i = 2; i < n; i++)
        ans = min({ans,min(a[i],a[n])/abs(i-n),
            min(a[i],a[1])/abs(i-1)});
    ans = min(ans,min(a[n],a[1])/abs(n-1));
    cout << ans;
    return 0;
}