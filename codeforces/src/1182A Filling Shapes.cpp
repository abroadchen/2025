//
// Created by Psy.C on 2026/12/16.
//

/**
真正学会的起点..
ksm(k) 实际上返回的是 2^k
f 初始为 1，每轮 f <<= 1（依次为 1, 2, 4, 8, …），表示当前位的权重。
k 每轮右移一位，取 k&1 判断某一位是否为 1。
若 k&1，则 r <<= f，即把 r 左移 f 位
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int ksm(int k) {
    int f = 1, r = 1;
    while (k) {
        if (k&1) r <<= f;
        f <<= 1; k >>= 1;
    }
    return r;
}
int main() {
    fast;
    int n; cin >> n;
    cout << (n&1 ? 0 : ksm(n>>1));
    return 0;
}