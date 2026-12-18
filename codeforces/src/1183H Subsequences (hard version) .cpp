//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
f[i][j][c]：考虑 前 i 个字符，能构成的不同、长度为 j、且以字符 c 结尾的子序列个数。
s[i][j] ：前缀和闭环前的汇总——前 i 个字符中，长度为 j 的所有不同子序列总数（对所有结尾字符累加）。即 s[i][j] = Σ_c f[i][j][c]。
去重核心（按结尾字符分类）：
当 c == a[i]（当前字符要作为结尾）时：f[i][j][c] += s[i-1][j-1]——即以 a[i] 结尾的长 j 子序列，由"前 i-1 个字符构成长 j-1 的任意子序列 + 补上 a[i]"得到，用 s[i-1][j-1]（前 i-1 全部）计数。这种以同一字符结尾只计一次，避免重复。
否则（结尾字符不是 a[i]）：f[i][j][c] += f[i-1][j][c]——沿用前 i-1 个字符中同样以 c 结尾的子序列个数，即不选 a[i]。
s[i][j] += f[i][j][c] 累加得到总不同子序列数。
全程 min(…, k) 截断防溢出。
于是 s[n][len] = 全串中长度为 len 的不同子序列总数
先设 s[n][0] = 1（空子序列）。
从 i = n 到 0 递减（长度从长到短，长度 = n-i）。
若该长度数量 s[n][i] > k，取 k 个，价值 k*(n-i)，k=0 结束；
否则全取：ans += s[n][i]*(n-i); k -= s[n][i]
所有子序列都取完仍不够 k 则无解输出 -1，否则输出最小总价值 ans
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define ll long long
using namespace std;
constexpr int N = 105;

int n;
ll k, f[N][N][26], s[N][N], ans;
string a;
int main() {
    fast;
    cin >> n >> k >> a; a = ' ' + a;
    rep(i,n) {
        f[i][1][a[i]-'a'] = 1;
        rep(j,i) {
            for (int c = 0; c < 26; c++) {
                if (c+'a' == a[i]) f[i][j][c] += s[i-1][j-1];
                else f[i][j][c] += f[i-1][j][c];
                if (f[i][j][c] > k) f[i][j][c] = k;
                s[i][j] += f[i][j][c];
            }
            if (s[i][j] > k) s[i][j] = k;
        }
    }
    s[n][0] = 1;
    for (int i = n; i >= 0; i--) {
        if (s[n][i] > k) { ans += k*(n-i); k = 0; break; }
        ans += s[n][i]*(n-i); k -= s[n][i];
    }
    if (k) { cout << "-1\n"; return 0; }
    cout << ans << '\n';
    return 0;
}