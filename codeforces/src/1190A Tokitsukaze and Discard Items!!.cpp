//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
读入 m 个待删下标，-- 转为 0 基（便于页码计算）
s++：每进入一次外层循环 = 完成一轮"按页删除"操作，操作次数加 1。
p[x] -= d：d 是此前已经删掉的总元素量。由于删除会让后面元素位置前移，p[x]-d 得到当前元素在"删后"数组中的实际页内位置。
内层 while：把下标 x 递增，只要「下一个元素的校正位置 (p[x]-d)/k 与已删除的前一个 (p[x-1]/k) 处于同一页」，就一并删掉（p[x]-=d），同时 x 前进。这就实现了"同一页内的所有待删元素一次性删除"。
d = x：一轮删完后，累计已删数更新为 x（已处理的下标个数）。
循环直到 x >= m（全部待删元素都处理完）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 1e5+5;
ll n, m, k, p[N], x, s, d;
int main() {
    fast;
    cin >> n >> m >> k;
    for (int i = 0; i < m; i++) cin >> p[i], p[i]--;
    while (x < m) {
        s++; p[x] -= d;
        while (++x < m && (p[x]-d)/k == p[x-1]/k) p[x] -= d;
        d = x;
    }
    cout << s;
    return 0;
}