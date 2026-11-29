//
// Created by Psy.C on 2026/11/29.
//

/**
真正学会的起点..
N = 2e5+5	数组长度上限
inf = 1e12	二分轮数上界（极大值）
h	怪物初始血量，ll 长整型
a[N]	每轮第 i 秒的累计伤害（前缀和后）
n	每轮的秒数
cin >> h >> n	读血量与每轮秒数
rep(i,n) cin >> a[i]	读每秒伤害
a[i] += a[i-1]	把 a 转成前缀和：a[i] = 前 i 秒的总伤害
例：原伤害 [-3, -1, -5] → 前缀和后 a = [-3, -4, -9]。
a[n] = -9 表示一轮总共造成 -9 伤害（怪物掉 9 点血）。
a[i] <= -h	前 i 秒总伤害已经把怪物血打到 ≤0
cout << i	直接输出秒数，结束程序
即第一轮内的某个时间点怪已经死了，无需考虑后续轮
a[n] >= 0	一整轮总伤害不为负（即不削血或不掉血）
输出 -1	每轮都杀不死甚至回血，永远打不倒，输出 -1
若一轮净伤害 ≥0，怪物血量不会无限下降，要么永远不死，要么前面已处理过，这里统一 -1
mid * abs(a[n]) 可能极大。用对数判断两数相乘会不会超过 1e17（log10(mid+1)+log10(|a[n]|+1) >= 17 表示两者相乘 ≥ 1e17 数量级）。若超了就把上界下移，跳过计算——避免 ll 溢出。
res = 怪物走了 mid 轮完整循环后的剩余血量（总血量 h，减去 mid 轮总共削 abs(a[n]) 每轮）。
因为 a[n] 是负数，mid * abs(a[n]) = mid 轮掉的血。
若走完 mid 轮怪就死了（剩余血 ≤0），那杀死时刻必然在第 mid 轮结束时或更早，这里先记成 mid*n（mid 轮第 n 秒），但实际还要检查关键的是最早能在 mid 轮内多早就死——通过下方更精细判断。不过这里先给 x 一个候选值
剩余血量 res > 0，说明 mid 轮后怪还活着，还要在第 mid+1 轮内继续打。
a[i] + res <= 0 表示下一轮前 i 秒的累计伤害足以把剩余 res 血量清零。
x = i + mid*n = 该秒的全局时刻（前 mid 轮 × n 秒 + 第 i 秒）。
若 x == -1 表示这 mid 轮（含下一轮前 i 秒）都没杀死怪 → 需要的轮数更多，l = mid+1 增大 mid。
否则找到候选 x，更新答案 t = x，并收紧右边界 r = mid-1，继续二分找更早的轮数
输出最早杀死怪物的全局秒数。若自始至终没找到（理论上前面 -1 分支已处理净伤害≥0 的情况，到这里 t 应已被赋值），t 即答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define ll long long
using namespace std;

constexpr ll N = 2e5+5, inf = 1e12;
ll h, a[N];
int n;
int main() {
    fast;
    cin >> h >> n;
    rep(i,n) cin >> a[i];
    for (int i = 2; i <= n; i++) a[i] += a[i-1];
    rep(i,n) if (a[i] <= -h) { cout << i << '\n'; return 0; }
    if (a[n] >= 0) { cout << -1 << '\n'; return 0; }
    ll l = 0, r = inf, t = -1;
    while (l <= r) {
        ll mid = (l+r)>>1, t1 = log10(mid+1), t2 = log10(abs(a[n])+1);
        if (t1 + t2 >= 17) { r = mid-1; continue; }
        ll res = h - mid*abs(a[n]), x = -1;
        if (res <= 0) x = mid*n;
        else { rep(i,n) if (a[i]+res <= 0) { x = i+mid*n; break; } }
        if (x == -1) l = mid+1; else { t = x; r = mid - 1; }
    }
    cout << t << '\n';
    return 0;
}