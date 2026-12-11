//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
当以 a[l] 为左边界时，右指针能扩到 r-1，则合法右端可从 l+1 .. r-1，共 (r-1)-(l+1)+1 = r-l-1 个，全部计入 ans。
条件 a[r]-a[l] <= a[l] → 即 a[r] <= 2*a[l]：右边界不大于左边界的 2 倍。
双指针的单调性：因为数组已排序，l 增大时 a[l] 增大，2*a[l] 增大，可覆盖的 r 只会右移不会左移，所以 r 只增不减——这正是同向双指针 O(n) 的原因（l 和 r 各自单调）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

constexpr int N = 2e5+5;

int n, a[N], ans;
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) { cin >> a[i]; a[i] = abs(a[i]); }
    sort(a+1, a+n+1);
    int l = 1, r = 0;
    while (l <= n) {
        if (a[r]-a[l] <= a[l] && r <= n) r++;
        else { ans += r-l-1; l++; }
    }
    cout << ans;
}


signed main() {
    fast;
    solve();
    return 0;
}