//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
a[ch] 记当前 'a'+ch 这个字符已经出现了多少次（扫到第 i 个位置时）。
b[k][ch] = 字符 'a'+ch 第 k 次出现的位置（1-based，即 i+1）。
于是 b[c][ch] 就表示"要拿到 c 个字符 ch，最快在第 b[c][ch] 个位置达成"。因为相同字符多次出现时，第 k 次出现的位置是单调递增的
统计 p 中每个字符的需求次数 c[i]。
对每种字符，b[c[i]][i] = 要让 s 前缀里该字符出现 ≥ c[i] 个，所需的最短前缀终点。
由于要同时满足所有 26 种字符，答案是这些位置里最靠后（最大）的那个，即 max
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j) for(int i=0, i##_end_=(j); i<i##_end_; ++i)
using namespace std;

constexpr int N = 1e6+5;
int n, m, a[26], b[N][26], c[26];
string s, p;
int main() {
    fast;
    cin >> n >> s >> m;
    rep(i,s.length()) { a[s[i]-'a']++; b[a[s[i]-'a']][s[i]-'a'] = i+1; }
    while (m--) {
        cin >> p;
        rep(i,26) c[i] = 0;
        rep(i,p.length()) c[p[i]-'a']++;//统计 p 中每种字符的需求个数
        int ans = 0;
        rep(i,26) ans = max(ans,b[c[i]][i]);//取各字符"第 c[i] 次出现位置"的最大值
        cout << ans << '\n';
    }
    return 0;
}