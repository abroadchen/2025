//
// Created by Psy.C on 2026/12/7.
//

/**
真正学会的起点..
n：买入价数组 a 的大小。
m：卖出价数组 b 的大小。
r：初始资金。
a[N]：买入价数组。
b[N]：卖出价数组
mn = 数组 a[1..n] 的最小值（最低买入价，最划算）。
mx = 数组 b[1..m] 的最大值（最高卖出价，最划算）
x = r / mn：用全部资金 r 除以最低买入价，即最多能买多少个（整数数量）。
两种选择，取较大者：
r：什么都不做，保留原资金（如果买卖亏本或没赚，就不买）。
r + (mx - mn)*x：买入 x 个（用 mn 价），再全部按 mx 价卖出。每件赚 (mx - mn)，共赚 (mx-mn)*x。
若 mx > mn（卖出价高于买入价）则有利可图，选策略 2；否则 max 保底返回 r（不亏）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 2e5+5;
int n, m, r, a[N], b[N];
int main() {
    fast;
    cin >> n >> m >> r;
    rep(i,n) cin >> a[i];
    rep(i,m) cin >> b[i];
    int mn = *min_element(a+1,a+n+1);
    int mx = *max_element(b+1,b+m+1);
    int x = r/mn;
    cout << max(r,r+(mx-mn)*x) << '\n';
    return 0;
}