//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
sum 是所有政党票数总和
若第 1 个党票数已严格超过半数，那它单独就满足，答案是 1 和 1（只选自己）
ans 从第 1 党票数起步，b[1]=1 标记选中；
对 i ≥ 2，若 a[i]*2 <= a[1]（票数不超过第 1 党一半）就选入，并入 ans。
选"小党"的原因：只有这些党不会让第 1 党失去第一位置，加入它们不会破坏"第 1 党票数最大"
若即便如此 ans 仍不超过半票，无解，输出 0
输出选中个数 tot 以及这些下标。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 105;
int n, a[N], sum, ans, b[N], tot = 1;
int main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i], sum += a[i];
    if (a[1] > sum/2) { cout << 1 << '\n' << 1 << '\n'; return 0; }
    ans += a[1], b[1] = 1;
    for (int i = 2; i <= n; i++)
        if (a[1] >= a[i]*2) { b[i] = 1; ans += a[i]; tot++; }
    if (ans <= sum/2) { cout << 0 << '\n'; return 0; }
    cout << tot << '\n';
    rep(i,n) if (b[i] == 1) cout << i << ' ';
    return 0;
}