//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
n：元素个数。
a[]：存所有的数。
d：当前"目标值"游标
d 初始化为 1（即从值 1 开始找）。
sort 将数组升序排序
若当前元素 a[i] 大于等于当前目标 d，就说明这个元素可以"承接"目标 d，于是把 d 增大 1（d++），继续匹配下一个更大的目标。
若 a[i] < d，说明这个元素太小、承接不了当前目标，跳过它（d 不变），继续看下一个
d-1：因为最后一次 d++ 后 d 指向"下一个没满足的值"，所以能到达的最大值就是 d-1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 2e5+1;
int n, a[N], d;
int main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i];
    d = 1;
    sort(a+1,a+n+1);
    rep(i,n) if (a[i] >= d) d++;
    cout << d-1 << '\n';
    return 0;
}