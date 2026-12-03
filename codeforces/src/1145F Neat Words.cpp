//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
数组 a 长度为 26，下标对应字母 A–Z（a[0]=A, a[1]=B, ...）。
每个字母被标记为 0 或 1，即把 26 个字母分成两组
组 1（值为 1）：A, E, F, H, I, K, L, M, T, V, W, X, Y, Z
组 0（值为 0）：B, C, D, G, J, N, O, P, Q, R, S, U
读入一个只含大写字母的字符串 b。
取第一个字母的组号 s = a[b[0]-'A']。
之后遍历每个字符，若任何字符的组号与第一个不同，输出 NO 并立即退出。
若全部字符同组，输出 YES。
即：判断字符串中所有字母是否都属于同一组（按 a 表定义的 0/1 分组）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 1e4+1;
int a[] = {1, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1};
char b[N];
int main() {
    fast; cin >> b;
    int n = strlen(b), s = a[b[0]-'A'];
    for (int i = 1; i < n; i++)
        if (a[b[i]-'A'] != s) { cout << "NO\n"; return 0; }
    cout << "YES\n";
    return 0;
}