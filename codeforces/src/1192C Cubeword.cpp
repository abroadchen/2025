//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
N=15：字符串长度上限相关（实际只用 3-10）。
M=65：字符类别数上限。62 个可打印字符（26 小写 + 26 大写 + 10 数字），+3 余量。
mod=998244353：常用 NTT 友好模数，用于计数取模。
把字符映射成 1..62 的数字 id。大小写、数字分三段。
114514 是兜底值（正常情况不会出现），防止越界。
used：用于去重（同一字符串只统计一次，正反算同一单词）。
cnt[i][a][b]：长度为 i、首字符映射为 a、尾字符映射为 b 的不同字符串个数。
f[i][a][b][c]：长度为 i，首 a、尾 b、尾 c（三个端点字符）的计数派生量（下面细看）
对每个输入单词 s：
若未用过，标记 used，并把 cnt[长度][首字符][尾字符]++。
reverse(s) 翻转字符串，若翻转后也没用过，再统计一次（因为一个词反过来也是"合法词"，只要没被之前的某个反向覆盖）。
效果：cnt[L][a][b] 统计的是全部互不重复（含反向未重复的）长度为 L、首=a、尾=b 的单词个数。若某单词正反都等于自己 / 反向已出现过，则只贡献 1 次
对每个长度 i（3-10）、每组有序三元组 (a,b,c)（保证 a≤b≤c 去重对称性），累加：
f[i][a][b][c] += cnt[i][a][d] * cnt[i][b][d] * cnt[i][c][d]。
d 遍历全部 62 个字符。含义是：固定一个"公共尾字符 d"，三个单词（各自首字符 a、b、c，尾字符都是 d）能"在尾端聚合"的组合计数。
外部循环 a≤b≤c 是为了去掉三元组排列顺序，避免重复计数（后面用 fac 乘回排列数）。
所以 f[i][a][b][c] = "存在一个尾 d，使首部分别为 a、b、c 的三条边都能以 d 收尾"的组合数 ≈ 三角形聚合计数
外层枚举 四元组 (a,b,c,d)，其中 a≤b≤c≤d（升序去重组合）。

计算四项乘积：
f[a b c]：以 d 为公共尾的三角形。
f[a b d]、f[a c d]、f[b c d]：其余三项。
这四项乘积 if 代表"四个不同尾字符分别/共同十字聚合"的组合——可以理解为四个单词环首尾相接的计数：四对首尾边界 (a,. )、(a,. )、(a,. )、(b,c,d) 等各自成三角形聚合。
乘 fac（排列重数）‍，因为 a,b,c,d 枚举时强制了大小顺序，但实际四条边交换顺序是不同排列，需乘对应排列数：
全不相等（4 个不同字符）：排列数 4! = 24。
恰有一处相邻相等：12。
a==b && c==d（两两相等）：6。
a==c || b==d：4。
a==d（对称/回文型）：1。
fac 近似于 "四点完全图的排列/对称数"，根据字符是否有重复选取合适的组合权重。用 mod 取模累积进 ans。
输出最终取模的答案。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i = j; i <= k; i++)
#define ll long long
using namespace std;

constexpr int N = 15, M = 65, mod = 998244353;
int p(char c) {
    if (c >= 'a' && c <= 'z') return c-'a'+1;
    if (c >= 'A' && c <= 'Z') return c-'A'+27;
    if (c >= '0' && c <= '9') return c-'0'+53;
    return 114514;
}

unordered_map<string,int> used;
ll cnt[N][M][M], f[N][M][M][M];
int main() {
    fast;
    int n; cin >> n;
    rep(i,1,n) {
        string s; cin >> s;
        if (!used[s]) used[s] = 1, cnt[s.size()][p(s[0])][p(s[s.size()-1])]++;
        ranges::reverse(s);
        if (!used[s]) used[s] = 1, cnt[s.size()][p(s[0])][p(s[s.size()-1])]++;
    }
    rep(i,3,10) rep(a,1,62) rep(b,a,62) rep(c,b,62) rep(d,1,62)
        f[i][a][b][c] = (f[i][a][b][c]+cnt[i][a][d]*cnt[i][b][d]%mod*cnt[i][c][d]%mod)%mod;
    ll ans = 0;
    rep(i,3,10) rep(a,1,62) rep(b,a,62) rep(c,b,62) rep(d,c,62) {
        int fac = 24;
        if (a == b || b == c || c == d) fac = 12;
        if (a == b && c == d) fac = 6;
        if (a == c || b == d) fac = 4;
        if (a == d) fac = 1;
        ans = (ans+f[i][a][b][c]*f[i][a][b][d]%mod*f[i][a][c][d]%mod*f[i][b][c][d]%mod*fac)%mod;
    }
    cout << ans;
    return 0;
}