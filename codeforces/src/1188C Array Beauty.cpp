//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
因为每个选择贡献 max−min，把它按 x=1,2,... 逐层拆开。solve(x) 返回的是极差 ≥ x 的选 k 数方案数。
对每个阈值 i，solve(i) − lst（上一层的值）恰为极差恰好 = i 的方案数 F_i，累加 i·F_i 即得总和。lst 存上一次的 solve 值。
a[] 已升序排序。
dp[i][j]：以第 i 个元素结尾，选了 j 个，且极差 ≥ x 的方案数（当前选中的最小值与 a[i] 的差…由 top 保证）。
q[i][j]：dp 的前缀和，q[top-1][j-1] 表示前 top-1 个中选 j-1 个的方案数和。
双指针 top
while (top < i && a[i]-a[top] >= x) top++;
top 是第一个使 a[i]-a[top] < x 的位置的前一个，即满足 a[i]-a[top] < x 的起点。
它的作用：保证选出的方案里最小元素与当前 a[i] 的差 < x 的部分被排除，从而丢掉极差不足 x 的方案（去重/筛选）。
说明：这里 top 递增由 a[i]-a[top]>=x 驱动，a 升序，随 i 增加 top 单调不减（双指针 O(n)）。
dp[i][j] = q[top-1][j-1]：以 i 结尾选 j 个，倒数第 2 个及之前的 j-1 个只能从前 top-1 个中选，从而保证 min 与 max 的根差 ≥ x。
再累计前缀和 q[i][j] = q[i-1][j] + dp[i][j]。
最后 res += dp[i][k] 汇总所有以 i 结尾选满 k 个的方案
排序后最大极差 = a[n]-a[1]。选 k 个时最小极差步长 1，所以阈值 i 从 (a[n]-a[1])/(k-1) 往下到 1。
对每个 i，solve(i) 计"极差 ≥ i 的方案数"，差分得到"恰好 = i"的方案数 F_i = solve(i)−solve(i+1)，贡献 i·F_i。
所有 i 相加 = 极差总和。取模修正负数
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 1010, mod = 998244353;

ll dp[N][N], q[N][N], n, a[N], k;
ll solve(ll x, ll top=1, ll res=0) {
    dp[0][0] = q[0][0] = 1;
    rep(i,n) {
        while (top < i && a[i]-a[top] >= x) top++;
        q[i][0] = q[i-1][0];
        rep(j,k) q[i][j] = (q[i-1][j]+(dp[i][j]=q[top-1][j-1]))%mod;
        (res+=dp[i][k])%=mod;
    }
    return res;
}

ll lst, ans, now;
int main() {
    fast;
    cin >> n >> k;
    rep(i,n) cin >> a[i];
    sort(a+1,a+n+1);
    for (int i = (a[n]-a[1])/(k-1); i; i--)
        (ans+=i*((now=solve(i))-lst))%=mod, lst = now;
    cout << (ans+mod)%mod;
    return 0;
}