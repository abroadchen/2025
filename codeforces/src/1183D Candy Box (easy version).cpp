//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
读入 n个数，用 a[val]++ 统计每个数值的出现次数。
a 数组即以数值为下标、值为出现次数的计数数组
把出现次数从大到小排序（cmp 定义 c > d，即降序）。排序后 a[1] 是出现次数最多的那个值的次数
p 初始为 inf（很大）。
第 i 轮：p-- 使 p 递减，然后 p = min(p, a[i]) 取当前该值的可用次数与累积限制的较小者，累加到 ans。
当 p 降到 0 时 break（后面已经不可能再贡献）。
含义：按次数从大到小，第 i 次挑取时，能拿到的"名额"受限于 i（下标）和该值剩余次数。也就是每次挑一个不同的值，第 i 次至多还能贡献 min(i, 剩余次数)，贪心排序使整体最大。
由于可组合推导，最终答案 ans 就是贪心后的最大得分
每组测试结束后把 a 前 n项清零
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
using namespace std;

constexpr int N = 2e5+10, inf = 2147483647;
bool cmp(int c, int d) { return c > d; }
int q, n, a[N], b;
int main() {
    fast;
    cin >> q;
    while(q--) {
        cin >> n;
        rep(i,n) { cin >> b; a[b]++; }
        sort(a+1,a+n+1,cmp);
        int ans = 0, p = inf;
        rep(i,n) {
            p--; p = min(p,a[i]); ans += p;
            if (p == 0) break;
        }
        cout << ans << '\n';
        rep(i,n) a[i] = 0;
    }
    return 0;
}