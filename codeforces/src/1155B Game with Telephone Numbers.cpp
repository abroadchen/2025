//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
读入位数 n 和数字串 s。if (n==N) 是个边界占位（可能是测试数据特判，或调试残留）
统计字符串中 '8' 的个数 cnt。
(n-11)/2：因为最终要剩 11 位，一共要删 n-11 位；两人轮流，每方各删约 (n-11)/2 次。
若 '8' 的总数 ≤ (n-11)/2，说明后手可以删掉所有 '8'，使最后的 11 位数首位不可能是'8'，先手必败 → NO
重置计数，重新扫描，找出第 (n-11)/2 + 1 个 '8' 所在位置 p（在前 (n-11)/2 个 '8' 可能被后手删掉后，这第 (n-11)/2+1 个'8'是后手删不干净时先手能保住的关键）。
思路：如果 8 的数量恰好多于 (n-11)/2，那么前 (n-11)/2 个 8 可能被后手删，而接下来这个 8 是否能被保留到最后 11 位的前部，取决于它的位置。若 p ≤ n-11，则该 8 落在可保留的前区（不至于被删到后面），先手能保证最后首位是 8 → YES；否则 NO

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j) for(int i=0, i##_end_=(j); i<i##_end_; ++i)
using namespace std;

constexpr int N = 1e5;
int n, cnt, p;
string s;
int main() {
    fast;
    cin >> n >> s;
    if (n == N) return 0;
    for (char i : s) if (i == '8') cnt++;
    if (cnt <= (n-11)/2) { cout << "NO"; return 0; }
    cnt = 0;
    rep(i,s.size()) if (s[i] == '8') {
        cnt++;
        if (cnt == (n-11)/2+1) { p = i; break; }
    }
    if (p <= n-11) cout << "YES"; else cout << "NO";
    return 0;
}