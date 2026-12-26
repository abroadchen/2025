//
// Created by Psy.C on 2026/12/26.
//

/**
真正学会的起点..
km = (len<<3)/n = 8*len/n：一个操作次数的估算上限（大概是基于"每次操作能改几个数、需要改多少"推导出的界）。
去重：把所有数按值分组，相同值归为一组，cnt[tot] 记录第 tot 组（值）的数量（频次）。
dm 从 1 开始，每次 <<1（倍增），循环 km 次。
若某次倍增后 tot ≤ dm，直接输出 0 返回 —— 表示组数太少，已经"覆盖得足够小"，答案就是 0（最小代价为 0）。
这是对"需要的操作次数 km"做的一种上界检查：如果组数 tot 在 km 次倍增内就被消灭，那么最小代价为 0。
把 tot 组按"数值"排成序列，窗口大小 = dm。
初始 window 覆盖位置 [dm+1, tot] 之外……实际逻辑：
先算 sum = 从 tot 到 dm+1 的 cnt 总和 = 末尾窗口之外、被保留下来的部分。
now 记录当前某个"被选中保留的范围"所需代价（即不在范围内的数的总数 = 需要被操作/删掉的数）。
然后滑动这个窗口，每滑一步：加入新进来的 cnt[i-1]、减去滑出的 cnt[i+dm-1]，更新 mn = min(mn, now)

窗口左端点 = i
窗口右端点 = i + dm - 1（因为含端点，所以 -1）
窗口长度 = (i+dm-1) - i + 1 = dm ✅
看窗口从位置 [i-1, i+dm-2] 移到 [i, i+dm-1]：

now += cnt[i-1];        // 新窗口左端 i-1 滑出了 → 要加回来
now -= cnt[i+dm-1];     // 新窗口右端 i+dm-1 滑进来了 → 要减掉
这里的关键是 now 的含义：now = 窗口「外」的数的总数（即需要被操作/挑选出来的数）。

当左端点从 i-1 变成 i 时，cnt[i-1]（原来在窗口里）现在滑出窗口了 → 变成"窗口外"，所以 now 要 加上 cnt[i-1]。
同时右端点从 i+dm-2 变成 i+dm-1 时，cnt[i+dm-1]（原来在窗口外）现在滑进窗口了 → 不再是"窗口外"，所以 now 要 减去 cnt[i+dm-1]。
*/
#include <bits/stdc++.h>
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define ll long long
using namespace std;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}
constexpr int N = 4e5+5;
ll a[N], b[N], cnt[N];
int main() {
    ll n = rd(), len = rd();
    rep(i,n) a[i] = rd();
    sort(a+1,a+n+1);
    ll km = (len<<3)/n, dm = 1, tot = 0, t = -1;
    rep(i,n) {
        if (t != a[i]) t = a[i], ++tot;//对相同值去重计数
        ++cnt[tot];
    }
    for (int i = 0; i < km; ++i) {
        dm <<= 1;
        if (tot <= dm) { cout << "0\n"; return 0; }
    }
    ll mn = 0, now = 0, sum = 0;
    for (int i = tot; i > dm; --i) sum += cnt[i];
    now = mn = sum;
    for (int i = 2; i <= tot-dm+1; ++i) {
        now += cnt[i-1]; now -= cnt[i+dm-1];
        mn = min(mn,now);
    }
    write(mn);
    return 0;
}