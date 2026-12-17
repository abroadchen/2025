//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
对于区间内每个 ，计算：

val = | j*(p+p) % (q+q) - q | = | 2pj mod 2q − q |
注意 j·2p mod 2q 永远落在[0,2q)内，所以减去q后取值范围是[-q,q)，取绝对值后落在[0,q]。目标就是找使这个值最小的j（即最接近“半周期”的那个点）
因为区间可能很大，不能O(len)逐个暴力算，所以采用分块优化：
sqn = sqrt(r-l+1)：块大小取根号级别。
分块遍历（第一个 for 循环）：把[l,r]分成若干块，对每个完整块只记录块的起点  和该起点的值 i*2p % (2q) 存入数组 a；对最后一个不完整块则直接内部暴力枚举（因为不足一个块长，代价小）
sort(a+1, a+1+k)：按 (值, 下标) 升序排序，operator< 定义为值不同按值排，值相同按 id 排。
排序后去重（第二个 for 循环）：把 v 相同的元素合并，只保留一个（a[s] 记录去重后数量）。
这使得 a 数组中存的是所有块起点的取值，且按值有序
遍历 i从 0 到 sqn-1，now 表示 (v0 + i·2p) mod 2q——这利用了等差数列模的性质：同一个块内，第 i个位置的模值 = 块起点模值 + i·2p (mod 2q)。
目标是让 |val − q| 最小，等价于让 (v + now) mod 2q 尽量接近q，即找 pos = (q − now) mod 2q，希望某个块起点值 v最接近 pos。
对去重后的有序数组 a 用 lower_bound 二分找到第一个 ≥ pos 的元素，用该元素及其前一个元素去更新最优解 (a1, a2)。这里用了 lower_bound 在排序后的数组上二分，复杂度 O(logk)。
比较逻辑：若找到更小的距离 a1，或距离相等但下标更小 a2，则更新最优解
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 1e5+5;
struct node { ll v, id; } a[N];
bool operator<(node x, node y) {
    return x.v == y.v ? x.id < y.id : x.v < y.v;
}

ll l, r, p, q;
int main() {
    fast;
    int T; cin >> T;
    while(T--) {
        cin >> l >> r >> p >> q;
        int sqn = sqrt(r-l+1), k = 0, s;
        ll a1 = LLONG_MAX, a2 = -1;
        for (ll i = l; i <= r; i += sqn) {
            if (i+sqn-1 <= r) a[++k] = {i*(p+p)%(q+q),i};
            else {
                for (int j = i; j <= r; ++j) {
                    ll val = abs(j*(p+p)%(q+q)-q);
                    if (val < a1 || (val == a1 && j < a2)) a1 = val, a2 = j;
                }
            }
        }
        sort(a+1,a+1+k); s = 1;
        for (int i = 2; i <= k; ++i)
            if (a[i].v != a[s].v) a[++s] = a[i];
        for (ll i = 0, now = 0; i < sqn; ++i, now=(now+(p+p))%(q+q)) {
            ll pos = (q-now+q+q)%(q+q);
            int t = lower_bound(a+1,a+1+s,node{pos,-1})-a;
            if (t <= s) {
                if (a[t].v-pos < a1 || (a[t].v-pos == a1 && a[t].id+i < a2))
                    a1 = a[t].v-pos, a2 = a[t].id+i;
            } else {
                if (q+q-(pos-a[1].v) < a1 || (q+q-(pos-a[1].v) == a1 && a[1].id+i < a2))
                    a1 = q+q-(pos-a[1].v), a2 = a[1].id+i;
            }
            --t;
            if (t >= 1) {
                if (pos-a[t].v < a1 || (pos-a[t].v == a1 &&a[t].id+i < a2))
                    a1 = pos-a[t].v, a2 = a[t].id+i;
            } else {
                if (q+q-(a[s].v-pos) < a1 || (q+q-(a[s].v-pos) == a1 && a[s].id+i < a2))
                    a1 = q+q-(a[s].v-pos), a2 = a[s].id+i;
            }
        }
        cout << a2 << '\n';
    }
    return 0;
}