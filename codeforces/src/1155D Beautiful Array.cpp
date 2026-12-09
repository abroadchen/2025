//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
dp[i]：以 a[i] 结尾、且这段从未进入乘 x 区的最大和（即全用原值或 0 起步）。
dp2[i]：以 a[i] 结尾、当前元素正处于乘 x 区间内的最大和。
dp3[i]：以 a[i] 结尾、乘 x 区间已经结束（已离开）的最大和
读入 n、乘数 x，和数组 a
经典最大子段和：dp[i] = max(dp[i-1], 0) + a[i]。即若前面的"未乘部分"和为正则续上，否则从 a[i] 重新开始
dp2[i] 表示 a[i] 被乘了 x（处于乘区内）。它可从三处转移来：
dp[i-1]：从"未乘段"直接进入乘区（开始乘 x）。
dp2[i-1]：上一个也已在乘区，延续。
0：从空开始。
取最大后加 a[i]*x
dp3[i]：a[i] 不乘 x（乘区已过去），只能从乘区刚结束 (dp2[i-1]) 或早已结束 (dp3[i-1]) 转移，加回原值 a[i]
对每个位置 i，从三种状态取最大值，全局取 max 即得最大子数组和。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<k; ++i)
#define ll long long
using namespace std;

constexpr int N = 3e5+10;
ll n, x, a[N], ans, dp[N], dp2[N], dp3[N];
int main() {
    fast;
    cin >> n >> x;
    rep(i,0,n) cin >> a[i];
    dp[0] = a[0];
    rep(i,1,n) dp[i] = a[i] + (dp[i-1]>0?dp[i-1]:0);
    dp2[0] = a[0]*x;
    rep(i,1,n) dp2[i] = a[i]*x + max(max(dp[i-1],dp2[i-1]),(ll)0);
    dp3[1] = a[1]+a[0]*x;
    rep(i,2,n) dp3[i] = a[i] + max(dp2[i-1],dp3[i-1]);
    rep(i,0,n) ans = max(max(dp[i],ans),max(dp2[i],dp3[i]));
    cout << ans << '\n';
    return 0;
}