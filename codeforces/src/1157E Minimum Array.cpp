//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
返回 x 最低位的 1 所对应的值，树状数组的标准操作
d[] 为树状数组，pos 从 0 开始 → 内部 ++pos 转成 1-based。在 pos 处加 k。
返回 [0,pos] 区间内标记（存在元素）的个数。
读入 n、数组 a（每个取模 n）。
读入 b 的值 t，取模 n 后在树状数组里 upd(t%n,1) 标记为可用元素（相当于集合 S = {t%n}）。
第一段范围 [0, n-a[i]-1]：
用二分夹出第一个 qry(mid)>0 的位置（即剩余元素中落在 [0, n-a[i]-1] 内的最小存在位置）。存到 a1。
⚠️ 注意这里二分找的是"最小存在位置"，但我们要的是第一段里最大的 y（越靠近 n-a[i]-1 越好）。
第二段范围 [n-a[i], n]：
同样二分，但通过 qry(mid)-t（其中 t=qry(n-a[i]-1)）得到 (n-a[i], mid] 区间内是否有剩余元素，找其中最小存在位置 a2。
若第一段无可用元素（a1==-1）→ 选第二段的 a2，输出 (a[i]+a2)%n，并从树状数组 upd(a2,-1) 删除。
若第二段无（a2==-1）→ 选第一段 a1。
两段都有 → 比较 (a[i]+a1)%n 与 (a[i]+a2)%n，选较小的那个输出并删除。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;++i)
#define int long long
using namespace std;

constexpr int N = 2e5+10;

int low_bit(int x) { return x & -x; }

int d[N], n;
void upd(int pos, int k) { for (++pos; pos <= n; pos += low_bit(pos)) d[pos] += k; }
int qry(int pos) {
    int ans = 0;
    for (++pos; pos > 0; pos -= low_bit(pos)) ans += d[pos];
    return ans;
}

int a[N];
signed main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i], a[i]%=n;
    rep(i,n) { int t; cin >> t; upd(t%n,1); }
    rep(i,n) {
        int l = 0, r = n-a[i]-1, a1 = -1, a2 = -1;
        while (l <= r) {
            int mid = (l+r)>>1, q = qry(mid);
            if (q > 0) a1 = mid, r = mid-1; else l = mid+1;
        }
        l = n-a[i]; r = n;
        int t = qry(n-a[i]-1);
        while (l <= r) {
            int mid = (l+r)>>1, q = qry(mid)-t;
            if (q > 0) a2 = mid, r = mid-1; else l = mid+1;
        }
        if (a1 == -1) { cout << (a[i]+a2)%n << ' '; upd(a2,-1); }
        else if (a2 == -1) { cout << (a[i]+a1)%n << ' '; upd(a1,-1); }
        else {
            if ((a[i]+a1)%n < (a[i]+a2)%n) cout << (a[i]+a1)%n << ' ', upd(a1,-1);
            else cout << (a[i]+a2)%n << ' ', upd(a2,-1);
        }
    }
    cout << '\n';
    return 0;
}