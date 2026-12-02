//
// Created by Psy.C on 2026/12/2.
//

/**
真正学会的起点..
若 n == 1，无需操作，直接输出 0。
读入原数组 a，并复制一份到 a2（a2 用于模拟操作过程）
对 a 排序，扫描找出出现次数最多的数 md（众数），其次数为 mx
最少操作次数 = 总元素数 − 众数出现次数（n - mx）。
若已是全众数（无需操作），直接结束
从左到右遍历，若左侧 a2[i-1] 已是众数 md，则把当前位置 i 也"改"为众数，并输出操作指令：
若 a2[i] > md，输出 "2 i i-1"（操作符 2：把 i 变成 i-1 的值）。
若 a2[i] < md，输出 "1 i i-1"（操作符 1）。
更新 a2[i] = a2[i-1] 使众数向右扩散。
从右到左：若右侧已是众数，则把左侧 i 改成众数并输出操作指令，实现众数向左扩散
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+5;
int n, a[N], a2[N], mx, md;
int main() {
    fast;
    cin >> n;
    if (n == 1) { cout << "0\n"; return 0; }
    for (int i = 1; i <= n; i++) { cin >> a[i]; a2[i] = a[i]; }
    sort(a+1, a+n+1);
    int cnt = 1;
    for (int i = 1; i < n; i++) {
        if (a[i] == a[i+1]) cnt++; else cnt = 1;
        if (cnt > mx) md = a[i], mx = cnt;
    }
    cout << n - mx << '\n';
    if (n - mx == 0) return 0;
    for (int i = 2; i <= n; i++)
        if (a2[i-1] == md) {
            if (a2[i] > a2[i-1]) cout << "2 " << i << ' ' << i-1 << '\n';
            else if (a2[i] < a2[i-1]) cout << "1 " << i << ' ' << i-1 << '\n';
            a2[i] = a2[i-1];
        }
    for (int i = n-1; i >= 1; i--)
        if (a2[i+1] == md) {
            if (a2[i] > a2[i+1]) cout << "2 " << i << ' ' << i+1 << '\n';
            if (a2[i] < a2[i+1]) cout << "1 " << i << ' ' << i+1 << '\n';
            a2[i] = a2[i+1];
        }
    return 0;
}