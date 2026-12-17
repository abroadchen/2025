//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
遍历除最大数外所有数，把不能被 a[n] 整除的存入 v（这些数与最大数可以共存）。
同时检查是否存在刚好等于 a[n] 的 1/2、1/3、1/5 的数，并分别置 ok[1]/ok[2]/ok[3]
初始答案 = 最大数 a[n]。
若 v 非空，加上 v 中最大的数（它与 a[n] 互不整除）。
再从大到小在 v 中找一个不被 v[sz-1] 整除的数加上（与两个已有数都互不整除），找到就 break
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define vi vector<int>
using namespace std;

constexpr int N = 2e5+10;
int q, n, a[N], ok[4];
vi v;
int main() {
    fast;
    cin >> q;
    while(q--) {
        cin >> n;
        rep(i,n) cin >> a[i];
        sort(a+1,a+1+n);
        rep(i,n-1) {
            if (a[n]%a[i] != 0) v.push_back(a[i]);
            if (a[i] == a[n]/2 && a[n]%2 == 0) ok[1] = 1;
            if (a[i] == a[n]/3 && a[n]%3 == 0) ok[2] = 1;
            if (a[i] == a[n]/5 && a[n]%5 == 0) ok[3] = 1;
        }
        int ans = a[n], sz = v.size();
        if (sz) ans += v[sz-1];
        for (int i = sz-2; i >= 0; i--)
            if (v[sz-1]%v[i] != 0) { ans += v[i]; break; }
        if (ok[1] && ok[2] && ok[3]) ans = max(ans,a[n]/30*31);
        cout << ans << '\n';
        ok[1] = ok[2] = ok[3] = 0; v.clear();
    }
    return 0;
}