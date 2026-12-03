//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
扫描区间 [l, r)，若出现 a[i] > a[i+1]（逆序），返回 false；否则该段是递增有序的，返回 true
分治函数：
若区间只有一个元素（l >= r）→ 长度 1。
若整个区间 [l,r] 已经有序（cmp 为真）→ 直接返回长度 r-l+1（剪枝，减少递归）。
否则把区间一分为二（mid），递归求左右两半各自的最长有序段，返回两者较大值
输出整个数组中最长递增连续子段的长度
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define mid ((l+r)>>1)
using namespace std;

constexpr int N = 20;
int a[N];
bool cmp(int l, int r) {
    for (int i = l; i < r; i++)
        if (a[i] > a[i+1]) return 0;
    return 1;
}
int solve(int l, int r) {
    if (l >= r) return 1;
    if (cmp(l,r)) return r-l+1;
    return max(solve(l,mid),solve(mid+1,r));
}

int main() {
    fast;
    int n; cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cout << solve(1,n);
    return 0;
}