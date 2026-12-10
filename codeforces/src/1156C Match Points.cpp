//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
读入 n 个数和差值要求 z，然后升序排序
最多能配的对数不可能超过 n/2（因为每对要 2 个数），所以二分上界是 n/2。
l=1 表示至少想配 1 对
假设要配 mid 对。
按照贪心：最小的 mid 个数 a[0..mid-1] 与 最大的 mid 个数 a[n-mid..n-1] 一一配对。
即 a[i] 配 a[n-mid+i]。因为数组已升序，这种"小配大"的配对方式是跨度最大、最容易满足差 ≥ z 的配对方式。
如果任何一对比 a[i] 和 a[n-mid+i] 的差还小于 z（即最小跨度配对都不满足），则这个 mid 不可行。
f=1（这组 mid 可以配成）→ 记录 ans=mid，尝试更大对数（l=mid+1）。
不可行 → 缩小（r=mid-1
输出能够满足条件的最大配对数
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define mid ((l+r)>>1)
using namespace std;

constexpr int N = 2e5+5;
int n, z, a[N];
int main() {
    fast;
    cin >> n >> z;
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a,a+n);
    int l = 1, r = n/2, ans = 0;
    while (l <= r) {
        bool f = 1;
        for (int i = 0; i < mid; ++i)
            if (a[n-mid+i] - a[i] < z) { f = 0; break; }
        if (f) { ans = mid; l = mid+1; } else r = mid-1;
    }
    cout << ans << '\n';
    return 0;
}