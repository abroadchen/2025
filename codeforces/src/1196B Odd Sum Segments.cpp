//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
b[] 存每个奇数在数组中的下标（从 1 开始、原顺序）
cnt < k：奇数不够分给 k 段 → NO。
(cnt-k)%2==0：即 cnt 与 k 同奇偶 → 可行。
否则 → NO。
（这就是核心判断：每段一个奇数打底，剩下的 cnt-k 个奇数需成对分配给某些段，故 cnt-k 必须为偶数。）
思路：前 p-1 个奇数各自单独成段，剩下的从 b[p]..b[cnt] 共 cnt-p+1 段。
循环让 p 每次加 2，直到剩的段数 cnt-p+1 == k（即恰好 k 段）。
由于前面已保证 (cnt-k)%2==0，这个 while 一定能收敛到正确 p。
b[cnt] = n：最后一段的右边界强制设为数组末尾（因为最后一段一定延伸到底，否则不覆盖全部元素）。
输出 b[p], b[p+1], ..., b[cnt] 作为分割点的右端点。
构造的意义：前几段各含1 个奇数（奇数段 → 和为奇数），剩下的 k 段中：

每段含奇数个奇数（段之间用 b[i] 分割，奇数间隔配对保证每段奇数个）；
且覆盖到数组末尾 lst = n。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 2e5+10;
int T, n, k, a[N], cnt, b[N];
int main() {
    fast;
    cin >> T;
    while (T--) {
        cin >> n >> k;
        rep(i,n) cin >> a[i];
        cnt = 0;
        rep(i,n) if (a[i]&1) b[++cnt] = i;
        if (cnt < k) cout << "NO\n";
        else if ((cnt-k)%2 == 0) {
            cout << "YES\n";
            int p = 1;
            while (cnt-p+1 > k) p += 2;
            b[cnt] = n;
            for (int i = p; i <= cnt; i++)
                cout << b[i] << " \n"[i==cnt];
        } else cout << "NO\n";
    }
    return 0;
}