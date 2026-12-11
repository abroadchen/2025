//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
s = "aeiou"：5 个字符。
in(x, y)：输出一个 x 行 × y 列 的矩阵（拍平成一行字符串）。
每个位置 (i,j) 输出字符 s[(i+j)%5]——按对角线周期模式填充，保证矩阵本身是"美丽"结构（每行/列都包含 5 个字符）。
(i+j)%5 是常见棋盘/斜条纹填充：横纵坐标和模 5，保证每行和每列都是 "aeiou" 的一个循环移位，整行整列字符不重复（这与原题"每行每列都出现所有 5 个字母"的约束对应）
1. k < 25 → 输出 -1

因为至少要 5×5=25 个字符才能形成合法矩阵，小于 25 无解。
2. 枚举 i 从 5 到 √k

找 k 的一个因数分解 k = i * (k/i)，要求两个因数都 ≥ 5。
一旦找到这样一组，就用 in(i, k/i) 构造并输出、直接结束。
3. 找不到 → 输出 -1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<(n); ++i)
using namespace std;

string s = "aeiou";
inline void in(int x, int y) { rep(i,x) rep(j,y) cout << s[(i+j)%5]; }

int k;
int main() {
    fast;
    cin >> k;
    if (k < 25) { cout << -1 << '\n'; return 0; }
    for (int i = 5; i*i <= k; ++i)
        if (k%i == 0 && k/i >= 5) { in(i,k/i); return 0; }
    cout << -1 << '\n';
    return 0;
}