//
// Created by Psy.C on 2026/12/2.
//

/**
真正学会的起点..
d1 = 序列 A 的末尾值（初始 -1），d2 = 序列 B 的末尾值（初始 inf）。
对每个元素 a[i]，尝试把它贪心地放进两个递增序列之一：
放进 A：要求 a[i] > d1（保持 A 递增），且满足 (a[i] >= d2 || a[i] < a[i+1])——即要么它不小于 B 的末尾（可放心放 A），要么它还能小于下一个元素（为后面的 B 留余地）。成功则 d1 = a[i]，并把该位置标记为 0。
放进 B：要求 a[i] < d2（保持 B 递减→这里其实是 B 也要求递增从后往前，但题目此处是"放不下 A 就放 B"）。成功则 d2 = a[i]，标记为 1。
两个都放不下 → 输出 NO 并退出。
若能成功分流，输出 YES，并输出每个位置的标记（0 或 1），表示它被分配到了哪个"递增子序列"
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

constexpr int N = 2e5+5, inf = 2e9;
int n, a[N];
int main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i];
    int d1 = -1, d2 = inf;
    rep(i,n) {
        if (a[i] > d1 && (a[i] >= d2 || a[i] < a[i+1]))
            d1 = a[i], a[i] = 0;
        else if (a[i] < d2) d2 = a[i], a[i] = 1;
        else { cout << "NO\n"; return 0; }
    }
    cout << "YES\n";
    rep(i,n) cout << a[i] << ' ';
    return 0;
}