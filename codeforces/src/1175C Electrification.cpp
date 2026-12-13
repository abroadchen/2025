//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
一维树状数组(点更新、前缀和查询),用来做差分数组的前缀和,即模拟区间加 1、点处求被覆盖次数;
tot 是离散化后坐标个数,init() 清空。
每个 a[i] 生成区间 [a[i]-w, a[i]+w]（端点收集到 all 用于离散化）;
对所有端点排序去重,得到排序坐标（离散化）;
对每个区间做差分加 1:add(l,1), add(r+1,-1);
用 ask(i)（前缀和）拿到每个离散坐标被覆盖的次数,找第一个 > k 的坐标返回其真实值 all[i];
返回前 init() 清空树状数组。
即:check(w) 的含义是 —— 半径 w 下,是否存在某个坐标被至少 k+1 个区间覆盖;若有则返回该"覆盖最密集"的坐标点,否则返回 -1
二分的是"区间半径 w";
check(mid) 可行（找到了覆盖 >k 的点）就把上界收到 mid,记录 ans=p;
否则需要更大 w,下界抬到 mid+1;
最终输出可行时找到的那个坐标点 ans。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define int long long
using namespace std;

constexpr int N = 1e6+5, inf = 1e18;

int tot;
struct BIT {
    int f[N];
    void init() { rep(i,tot) f[i] = 0; }
    void add(int p, int v) { for (; p <= tot; p += p&-p) f[p] += v; }
    int ask(int p) {
        int res = 0;
        for (; p; p -= p&-p) res += f[p];
        return res;
    }
} tr;

int n, all[N], a[N], k;
int check(int w) {
    rep(i,n) {
        all[i] = max(a[i]-w,1ll);
        all[n+i] = a[i]+w;
    }
    sort(all+1,all+2*n+1);
    tot = unique(all+1,all+2*n+1)-all-1;
    rep(i,n) {
        //区间左端点编号
        int l = lower_bound(all+1,all+tot+1,a[i]-w)-all,
        r = lower_bound(all+1,all+tot+1,a[i]+w)-all;
        tr.add(l,1), tr.add(r+1,-1);
    }
    int p = -1;
    rep(i,tot) if (tr.ask(i) > k) { p = all[i]; break; }//找首个覆盖次数>k的点
    return tr.init(), p;
}

signed main() {
    fast;
    int T; cin >> T;
    while (T--) {
        cin >> n >> k;
        rep(i,n) cin >> a[i];
        int l = 0, r = inf, ans = -1;
        while (l < r) {
            int mid = (l+r)>>1, p = check(mid);
            if (p != -1) r = mid, ans = p; else l = mid+1;
        }
        cout << ans << '\n';
    }
    return 0;
}