//
// Created by Psy.C on 2026/12/7.
//

/**
真正学会的起点..
n 行、m 列的矩阵 a，上限 510。
输出是波兰语 TAK(是) / NIE(否)
计算全部选第 1 列时的异或：x = a[1][1] ^ a[2][1] ^ ... ^ a[n][1]。
若 x > 0（非零）‍：已经找到异或非零的方案（每行都选第 1 列），输出 "TAK" 和每一行都选第 1 列（输出 n 个 "1"），结束
若第 1 列异或为 0（全部选第1列不满足），则在所有元素中找任意一个 a[i][j] != a[i][1]（第 i 行里有一个非首列元素与首列元素不同）‍的格子。
找到后：
输出 "TAK"。
第 1-i-1 行仍选第 1 列（输出 "1 "）。
第 i 行选第 j 列（输出 j）。
第 i+1-n 行仍选第 1 列（输出 "1 "）。
结束。
为什么这样一定异或非零：原全部选第1列的异或 = 0。只把第 i 行从第 1 列（a[i][1]）换成第 j 列（a[i][j]），异或从 0 变成 0 ^ a[i][1] ^ a[i][j] = a[i][1] ^ a[i][j]，且因为 a[i][j] != a[i][1]，所以 a[i][1] ^ a[i][j] ≠ 0 → 总异或非零。
若遍历所有行所有列都没找到任何 a[i][j] != a[i][1]，说明整行都相同（每行所有元素相等）‍，那么无论怎么选，异或恒等于第1列的异或（=0），输出 "NIE"（无法构造非零异或）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 510;
int n, m, a[N][N];
int main() {
    fast;
    cin >> n >> m;
    rep(i,n) rep(j,m) cin >> a[i][j];
    int x = a[1][1];
    for (int i = 2; i <= n; i++) x ^= a[i][1];
    if (x > 0) {
        cout << "TAK\n";
        rep(i,n) cout << "1 ";
        return 0;
    }
    rep(i,n) for (int j = 2; j <= m; j++) if (a[i][j] != a[i][1]) {
        cout << "TAK\n";
        rep(k,i-1) cout << "1 ";
        cout << j << ' ';
        for (int k = i+1; k <= n; k++) cout << "1 ";
        return 0;
    }
    cout << "NIE";
    return 0;
}