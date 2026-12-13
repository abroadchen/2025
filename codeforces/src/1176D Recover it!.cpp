//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
vis[x] = x 的最小质因子；
pos[x] = 若 x 是质数，则是它在质数表里的序号（第几个质数）‍，如 pos[2]=1, pos[3]=2, pos[5]=3…；
这是标准线性筛（欧拉筛），O(N)。
读入 2n 个数并计数。
若 i 是质数，输出的是 a=pos[i]（即"第 pos[i] 个质数"，也就是输出那个质数本身），并把该质数与其作为某个其余数的 spf 消耗；若 i 是合数，输出 i 本身，并消耗它的最小质因子 vis[i]。

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
using namespace std;

constexpr int N = 2750131;

int vis[N+5], p[N+5], k, pos[N+5];
void seive() {
    for (int i = 2; i <= N; i++) {
        if (vis[i] == 0) { vis[i] = i; p[++k] = i; pos[i] = k; }
        for (int j = 1; j <= k; j++) {
            if (p[j] > vis[i] || i*p[j] > N) break;
            vis[i*p[j]] = p[j];
        }
    }
}

int n, cnt[N+5];
int main() {
    fast;
    seive();
    cin >> n;
    for (int i = 1, x; i <= 2*n; i++) { cin >> x; cnt[x]++; }
    for (int i = N; i >= 2; i--) while (cnt[i] > 0) {
        if (pos[i] != 0) {
            int a = pos[i]; cnt[i]--; cnt[a]--;
            cout << a << ' ';
        } else {
            int t = i/vis[i]; cnt[i]--; cnt[t]--;
            cout << i << ' ';
        }
    }
    return 0;
}