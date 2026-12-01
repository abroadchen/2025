//
// Created by Psy.C on 2026/11/30.
//

/**
真正学会的起点..
给定 n 个站、每站 k 个点（共有 n*k 个位置），在圆上以某种步长遍历，给定起点偏移 a、b，求可达位置数的最大公约、最小公约之类——实际是在枚举所有形如 a+b, k-a+b, k-b+a, k-a-b 加 t·k 的步长，对每个步长 step 计算 n*k / gcd(n*k, step)，取最大/最小值。
四个 while 循环结构完全相同，只是初始 step 不同：
a+b
k-a+b
k-b+a
k-a-b
每个循环：从该初始步长开始，step += k 直到超过 n*k，期间若 step != 0 则更新 mx/mn。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr ll inf = 1e18;
ll n, k, a, b;
ll mx = -inf, mn = inf;
void solve(ll step) {
    step = fabs(step);
    while (step <= n*k) {
        if (step) {
            mx = max(mx, n*k/__gcd(n*k,step));
            mn = min(mn, n*k/__gcd(n*k,step));
        }
        step += k;
    }
}

int main() {
    fast;
    cin >> n >> k >> a >> b;
    solve(a+b); solve(k-a+b); solve(k-b+a); solve(k-a-b);
    cout << mn << ' ' << mx << '\n';
    return 0;
}