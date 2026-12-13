//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
把读入的 n 变成 2^n(值域 [0, 2^n)),x 是待剔除的元素
清空标记数组 v;
标记 x 已被使用(元素集合里排除 x)。
v[i^x] 是 i 与 x 异或的结果。

从头枚举 i=1..n-1,遇到未用的数 i:
把它加入答案 ans;
同时标记 i 和 i^x 为已用。
这里 v[i] = v[i^x] = 1 的关键:

因为 i 和 i^x 是成对出现的(互为"x-配对"),且 x 本身已被排除;
一旦选了 i,就保证 i^x 不会再选,从而保证之后构造的前缀异或不会撞到 x（详见下）。
为何只从 1 开始、不碰 0:0 只在初始状态有意义,不属于被选元素。
先输出答案个数 cnt;
若非空,先输出 ans[0]，再逐个输出相邻元素的异或 ans[i]^ans[i-1]（题目要求输出的是"构造序列",其前缀异或就是 ans,所以第 i 个元素为异或差分）。
开头的 if (cnt) cout << ans[0]...:只有当 cnt≥1 时才输出第一个元素（否则 ans[0] 无意义）;
结尾的 if (cnt) cout << '\n':只有当 cnt≥1（确实输出过内容）时才补一个换行。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 3e5;
int n, x, ans[N], cnt;
bool v[N];
int main() {
    fast;
    while (cin >> n >> x) {
        n = 1<<n;
        memset(v, 0, sizeof(v));
        v[x] = 1;
        for (int i = 1; i < n; i++)
            if (v[i] == 0) {
                ans[cnt++] = i;
                v[i] = v[i^x] = 1;
            }
        cout << cnt << '\n';
        if (cnt) cout << ans[0] << ' ';
        for (int i = 1; i < cnt; i++) cout << (ans[i]^ans[i-1]) << ' ';
        if (cnt) cout << '\n';
    }
    return 0;
}