//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
a 从 n 回绕到 0 再 ++ → 变成 1,实现环形前进。
b 每次减 1,到 0 回绕为 n,实现环形反向前进。
每一步走完后检查是否重叠在同一格。
这是一个纯模拟循环,时间复杂度 O(相遇所需步数)
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, a, x, b, y;
int main() {
    fast;
    cin >> n >> a >> x >> b >> y;
    while (1) {
        if (a == x || b == y) { cout << "NO"; return 0; }
        if (a == n) a = 0;
        a++, b--;
        if (b == 0) b = n;
        if (a == b) { cout << "YES"; return 0; }
    }
}