//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
n：公交车数量。
t：你到达车站的时间。
s, d：分别临时存储每路的首班发车时间、发车间隔。
f[]：时间轴标记数组，f[x] 存"在时间 x 发车的公交编号"

读入公交车数 n 与到达时间 t。
对每路车 i：
读入首班时间 s 与间隔 d。
内层循环 j 从 s 开始，每次加 d，直到超过 N，把这些发车时刻全部标记为第 i 路车：f[j] = i
注意：f[j] = i 是覆盖式赋值。若不同路车在同一时刻发车，i 较大的会覆盖较小的（即最终保留的是编号最大的那路车）。对本题通常无冲突或可接受
从你的到达时间 t 开始向后扫描（i = t，无上限循环）：
找到第一个 f[i] != 0（即有一路车在时间 i 发车）的时刻，输出该路车编号并终止
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5;
int n, t, s, d, f[N+10];
int main() {
    fast;
    cin >> n >> t;
    for (int i = 1; i <= n; i++) {
        cin >> s >> d;
        for (int j = s; j <= N; j += d) f[j] = i;
    }
    for (int i = t; ; i++)
        if (f[i]) { cout << f[i] << '\n'; return 0; }
}