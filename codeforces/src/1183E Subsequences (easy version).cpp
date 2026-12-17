//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
lst[c]：记录字符 c 最近一次出现的下标；pre[i] 记录字符 s[i] 上一次出现的下标（没有则 0）。
dp[i][j] 表示用 s 的前 i 个字符能构成的不同、长度为 j 的子序列个数。
基础是 dp[i][j] = dp[i-1][j] + dp[i-1][j-1]（通常的"选/不选第 i 个"组合）。
if (pre[i] > 0) dp[i][j] -= dp[pre[i]-1][j-1]：去重——若当前字符 s[i] 之前出现过，那么用 s[i] 构造且长度 j 的子序列中，以之前那次字符为结尾、倒数第二个位置取dp[pre[i]-1][j-1] 的那些，会和以本次为结尾的重复，需减掉。
这样 dp[n][len] 就是全串中每一种长度的不同子序列数量
从最长 cur = n 开始（长度为 n 的子序列只有 1 个，价值 n）。
每轮取 x = min(k, dp[n][cur])：最多取该长度需要的个数与剩余 k 的较小者。
ans += x*(n-cur)：每个该长度的子序列价值为 n-cur，累加该轮价值。
k -= x 更新剩余需要。
一直 cur-- 到 0。
若循环结束后 k > 0 说明所有不同子序列都取完了还不够 k，无解输出 -1；否则输出累计价值 ans。
这样得到的就是按长度从长到短取够 k 个不同子序列所需的最小总价值
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define int long long
using namespace std;

constexpr int N = 105;
int n, k, pre[N], lst[30], dp[N][N];
string s;
signed main() {
    fast;
    cin >> n >> k >> s; s = ' ' + s;
    rep(i,n) { pre[i] = lst[s[i]-'a']; lst[s[i]-'a'] = i; }
    dp[0][0] = 1;
    rep(i,n) {
        dp[i][0] = 1;
        rep(j,i) {
            dp[i][j] = dp[i-1][j] + dp[i-1][j-1];
            if (pre[i] > 0) dp[i][j] -= dp[pre[i]-1][j-1];
        }
    }
    int cur = n, ans = 0;
    while (cur >= 0 && k > 0) {
        int x = min(k,dp[n][cur]);
        ans += x*(n-cur); k -= x; cur--;
    }
    if (k > 0) cout << "-1\n"; else cout << ans << '\n';
    return 0;
}