//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
dp[i][1]  // 第 i 位选 a[i] 时，前 i 位能取到的最大和
dp[i][2]  // 第 i 位选 b[i] 时，前 i 位能取到的最大和
第 1 位只有两个选择：选 a[1] 或 b[1]。
c1 = 目前"以选 a 结尾"的最大值；c2 = 目前"以选 b 结尾"的最大值。
（初始即第 1 位的两个终态。）
第 i 位选 a[i] ——由于相邻不能同列，前一位（第 i-1 位）‍必须选过 b，所以取 c2（b 侧历史最大）+ a[i]。
第 i 位选 b[i] ——同理取 c1（a 侧历史最大）+ b[i]。
用 c1/c2 维护"历史最大"，避免了写 max(dp[i-1][1], dp[i-2][1]...) 的多重回溯——因为相邻不同列的约束下，"选 a"只需向前看 b 的全局最大即可。这是对朴素 O(n²) 的优化：把二维历史压缩成两个滚动最大值 ✅。
走到第 n 位，最后一个选了 a 或选了 b 的较大值即为答案。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define int long long
using namespace std;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
constexpr int N = 1e5+5;
int n, a[N], b[N], dp[N][5], c1, c2;
signed main() {
    fast;
    n = rd();
    rep(i,n) a[i] = rd();
    rep(i,n) b[i] = rd();
    dp[1][1] = a[1], dp[1][2] = b[1]; c1 = a[1], c2 = b[1];
    for (int i = 2; i <= n; i++) {
        dp[i][1] = c2 + a[i]; dp[i][2] = c1 + b[i];
        c1 = max(c1,dp[i][1]); c2 = max(c2,dp[i][2]);
    }
    cout << max(dp[n][1],dp[n][2]);
    return 0;
}