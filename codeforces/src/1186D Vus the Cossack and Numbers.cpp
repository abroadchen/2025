//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
给 n 个实数 a[1..n]（可正可负，非整数），要对每个数取整得到整数 b[i]，满足：
每个 b[i] 在 a[i] 的下取整 ⌊a⌋ 和上取整 ⌈a⌉ 之间（即 b[i] ∈ {⌊a⌋, ⌈a⌉}）；
所有 b[i] 的总和恰为 0。
保证存在满足条件的取整方案，输出任意一种（注意可能不止一组解）。这就是 CF 经典题"取整凑零"
对每个 a[i]，先取下取整 floor(a[i])：
负数 (int)(a[i]-0.99999999) 是为处理浮点精度，等价于向下取整（因为 C++ 强转 (int) 是向 0 截断，对负数会变成向上取整，所以减去一个略小于 1 的数修正）。
非负数 (int)a[i] 就是 floor。
sum = 所有下取整之和。
第一遍结束时 sum ≤ 0（因为下取整 ≤ 原值，且数学上 Σ⌊a⌋ 与目标 0 的差等于"分数部分之和"）
逐项把某些 b[i] 从"下取整"改成"上取整"，每次 sum++（因为 b 从 ⌊a⌋ 变为 ⌈a⌉，总和 +1）。
只有当 a[i] 不是整数（a[i]-(int)a[i] != 0）时才能改；整数时 ⌊a⌋ = ⌈a⌉，改不改没意义，continue 跳过。
循环直到 sum == 0。
由于第一遍的 sum ≤ 0（非正），且共有 n 个非整数可以各 +1，只要 Σ分数部分所形成的缺口能被补足，就能达到 0
顺序输出每个 b[i]，每行一个
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
using namespace std;

constexpr int N = 1e6+10;
int n, b[N];
double a[N];
int main() {
    fast;
    while (cin >> n) {
        int sum = 0;
        rep(i,n) {
            cin >> a[i];
            if (a[i] < 0) b[i] = (int)(a[i]-0.99999999);
            else b[i] = (int)a[i];
            sum += b[i];
        }
        rep(i,n) {
            if (sum == 0) break;
            if (a[i]-(int)a[i] == 0) continue;
            if (a[i] < 0) b[i] = (int)a[i], sum++;
            else b[i] = (int)(a[i]+0.99999999), sum++;
        }
        rep(i,n) cout << b[i] << '\n';
    }
    return 0;
}