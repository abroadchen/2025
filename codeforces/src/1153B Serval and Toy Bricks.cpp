//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
n：行数。
m：列数。
h：读进来了但本体没有使用（只在 cin >> n >> m >> h 里读掉，可看作占位/题目给出但未用）。
a[N]：长度 m 的一维数组（列相关）。
b[N]：长度 n 的一维数组（行相关）。
c[N][N]：最终要输出的 n×m 结果矩阵。
f[N][N]：n×m 布尔矩阵，标记每个格子是否"有效/可见"

读入行数 n、列数 m、以及未使用的 h。
第一行读入 m 个数到 a[]（每列的值）。
然后读入 n 个数到 b[]（每行的值）。
读入 n×m 的布尔矩阵 f（0/1）。这就是"哪些格子要填数"的标记。
对于每个格子 (i,j)：
若 f[i][j] 为真（该位有效），则填 min(a[j], b[i])——取列值 a[j] 与行值 b[i] 的较小者。
若 f[i][j] 为假，c[i][j] 保持初值 0（静态数组默认 0）。
按行输出整个结果矩阵，每行元素空格分隔、行尾换行。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 110;
int n, m, h, a[N], b[N], c[N][N];
bool f[N][N];
int main() {
    fast;
    cin >> n >> m >> h;
    rep(i,m) cin >> a[i];
    rep(i,n) cin >> b[i];
    rep(i,n) rep(j,m) cin >> f[i][j];
    rep(i,n) rep(j,m) if (f[i][j]) c[i][j] = min(a[j],b[i]);
    rep(i,n) {
        rep(j,m) cout << c[i][j] << ' ';
        cout << '\n';
    }
    return 0;
}