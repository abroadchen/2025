//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
前缀和数组 a，a[i] 表示从 1 到 i（含）共有多少个 vv 对。
(s[i]=='v' && s[i-1]=='v') 对每个位置判断它和前一字符是否构成 vv（取值 0/1）
b[i] 从右往左递推，表示从 i 到末尾共有多少个 vv 对
对每个位置是 o 的字符：左边 vv 数 = a[i-1]，右边 vv 数 = b[i+1]。
组合该 o 为中间的"O"，左右各取一个 vv 当"W"，则贡献 a[i-1] × b[i+1] 个 W o W。

"W" 的定义：题面把 vv（连续两个 v）当成一个 W。s[i]=='v'&&s[i+1]=='v' 恰好统计这种"对"；连续 3 个 v 会形成 2 个 vv 对，依次类推【边界1】。
分界字符：以 o 为中间，条件是 s[i]=='o'，且左右各用 a[i-1]、b[i+1] 排除该 o 自己【边界2】。
由于每对 vv 来自相邻位置，前缀/后缀定义需首尾处理（s=' '+s 用于哨兵、b 下标到 n+1）【边界2】。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e6+10;
string s;
int n;
ll a[N], b[N], ans;
int main() {
    fast;
    cin >> s; s = ' ' + s; n = (int) s.size();
    rep(i,n) a[i] = a[i-1] + (s[i] == 'v' && s[i-1] == 'v');
    for (int i = n; i >= 1; i--)
        b[i] = b[i+1] + (s[i] == 'v' && s[i+1] == 'v');
    rep(i,n) if (s[i] == 'o') ans += a[i-1]*b[i+1];
    cout << ans;
    return 0;
}