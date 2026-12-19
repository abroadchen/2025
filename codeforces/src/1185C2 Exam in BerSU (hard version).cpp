//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
被保留的数都在 q；
被剔除的数都在 d；
sum = q 中元素和（即"当前保留下来的总和"
lim：扣掉必须保留的当前数后，前面保留的数总和的上限
如果 q 中最大的数比 d 中最小的数还大，说明"删错了"——应该保留 d 里那个小数，把 q 里的大数踢出去。
于是从 q 弹出最大，塞进 d；sum 相应减掉。
作用：保证 q 里都是相对较小的数、d 里都是相对较大的数，为后续贪心做准备。
当保留的总和 sum > lim（超出额度）时，从 q 中弹出最大的数放进 d（剔除）。
重复直到 sum <= lim。
这是核心贪心：要删就删最大的，删到不超限为止
如果剔除堆 d 里有较小的数，且把它加回来后总和仍 ≤ lim（额度还有剩余），就把它放回 q（保留它，减少剔除数）。
目的：在保证不超限的前提下，尽量少剔数，也就是让剔除数降下来。
输出当前剔除个数
把当前数加入保留堆
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 1e6+5;
int n, m, t[N], sum;
priority_queue<int> q;
priority_queue<int,vector<int>,greater<>> d;
signed main() {
    fast;
    cin >> n >> m;
    rep(i,n) cin >> t[i];
    rep(i,n) {
        int lim = m - t[i];
        while (!q.empty() && !d.empty() && q.top() > d.top())
            sum -= q.top(), d.push(q.top()), q.pop();
        while (!q.empty() && sum > lim)
            sum -= q.top(), d.push(q.top()), q.pop();
        while (!d.empty() && sum + d.top() <= lim)
            sum += d.top(), q.push(d.top()), d.pop();
        cout << d.size() << " \n"[i==n];
        q.push(t[i]), sum += t[i];
    }
    return 0;
}