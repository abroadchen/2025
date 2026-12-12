//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
a[i] 是二元组：first = 值，second = 该值的原下标（第几个位置）。
w1[]、w2[] 是两个树状数组。
单点更新、前缀求和的标准树状数组，只是把值域开到了 N。
qry 返回取模后的前缀和
读入 n 个值，记录每个值的原位置。
按值从小到大排序 → 处理时按值升序依次插入
关键思想（由小到大插入）‍：当处理到某个值 v 时，所有比 v 更小的值都已经插入树状数组，因此可以用树状数组方便地确定"以 v 为最小值的子区间"的左右边界。
w1 以下标 pos 为键，累加 pos → 记录"已出现(更小)元素在原序列中的位置之和 + 出现次数相关信息"。
w2 以 n-pos+1 为键，累加 n-pos+1 → 反过来记录从右端的索引。
add(a[i].second, a[i].second, w1)：把当前值的位置 pos 插入 w1。
add(n-a[i].second+1, n-a[i].second+1, w2)：把 n-pos+1 插入 w2。
qry(a[i].second, w1) = 所有位置 ≤ pos 的已插入（更小）元素位置之和。这些是当前值的左侧候选。
qry(n - a[i].second, w2) = 所有对应 n-j+1 ≤ n-pos，即原位置 > pos（右侧）的已插入元素，其 n-j+1 之和。这些是右侧候选。
综合起来，s 统计了"以当前值 v 为区间最小值的所有可能的左右边界组合数"的某种加权重计数，最后乘上 v 累加到答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; ++i)
#define low_bit(x) ((x)&-(x))
#define ii pair<int,int>
#define int long long
using namespace std;

constexpr int N = 1e6+10, mod = 1e9+7;

void add(int x, int v, int *w) { while (x < N) w[x] += v, x += low_bit(x); }
int qry(int x, int *w) {
    int s = 0;
    while (x) { (s += w[x]) %= mod; x -= low_bit(x); }
    return s%mod;
}

int n, w1[N], w2[N], ans;
ii a[N];
signed main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i].first, a[i].second = i;
    sort(a+1,a+1+n);
    rep(i,n) {
        add(a[i].second, a[i].second, w1);
        add(n-a[i].second+1,n-a[i].second+1,w2);
        int s = qry(a[i].second,w1)*(n-a[i].second+1)%mod;
        (s += a[i].second*qry(n-a[i].second,w2)%mod)%=mod;
        (ans += a[i].first*s%mod)%=mod;
    }
    cout << ans << '\n';
    return 0;
}