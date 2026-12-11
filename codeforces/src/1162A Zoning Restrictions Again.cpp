//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
区间约束取 min：
a[j] = min(a[j], z) 对每个位置 j 施加"不超过 z"的上限。初始 a[j]=0x3f3f3f3f（极大），经所有 m 个区间取 min 后，a[j] = 覆盖 j 的所有区间中 z 的最小值，即该位置允许的最大价格。

全局上限 h：
若某些位置没被任何约束覆盖，a[j] 仍是极大值，此时 if (a[i] > h) a[i] = h 把上限压到 h。

贪心取最大 + 平方：
每个位置都取它能取的最大值 min(区间下限最小者, h)，由于平方函数 v² 单调递增，逐位置取最大即得到全局最大 Σ v²。

关于排序 cmp：
这里 sort(a+1,a+n+1,cmp) 是冗余/无效的——因为后面只计算 Σ a[i]²，求和与元素顺序无关
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define ll long long
using namespace std;

constexpr int N = 500;
bool cmp(int a, int b) { return a > b; }
int a[N], n, h, m, x, y, z;
ll ans;
int main() {
    fast;
    memset(a,0x3f,sizeof(a));
    cin >> n >> h >> m;
    rep(i,m) {
        cin >> x >> y >> z;
        for (int j = x; j <= y; j++) a[j]= min(a[j],z);
    }
    sort(a+1,a+n+1,cmp);
    rep(i,n) {
        if (a[i] > h) a[i] = h;
        ans += a[i]*a[i];
    }
    cout << ans;
    return 0;
}