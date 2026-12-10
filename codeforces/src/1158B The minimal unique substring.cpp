//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
变换 (n-k)/2 得到"每两段之间需补的 0 数"，然后就是"k 个 0 + 1"循环。
遍历位置 i。
while (i <= n && j < k)：连续输出 k 个 0（用 j 计数，j 从0到k-1，共 k 个 0），同时推进 i。
每次输出完这段 0 后，if (i<=n) cout<<1; 输出一个 1 作为段的结尾/分隔
也就是说：每 k 个 0 后面跟一个 1，重复，直到占满 n 个位置（末尾若不足则直接停）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, k;
void solve() {
    cin >> n >> k; k = (n-k)>>1;
    for (int i = 1; i <= n; i++) {
        int j = 0;
        while (i <= n && j < k) i++, j++, cout << 0;
        if (i <= n) cout << 1;
    }
}

int main() {
    fast;
    solve();
    return 0;
}