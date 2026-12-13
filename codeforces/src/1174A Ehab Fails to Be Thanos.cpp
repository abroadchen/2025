//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
a[1] 是第一个读入的数;
每读一个数,若与 a[1] 不同,置 f=0;
循环结束时,f 为真 ⟺ 2n 个数全部相等。
 需要把 2n 个数分成两堆各 n 个,让两堆内容不完全相同。）
如果 2n 个数全部相等,则无论怎么分成两堆,两堆必然内容相同 → 无法构造,输出 -1。
对所有 2n 个数升序排序;
原样输出排序后的整个序列。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

constexpr int N = 2e3+5;
int n, a[N];
signed main() {
    fast;
    cin >> n;
    bool f = 1;
    for (int i = 1; i <= 2*n; ++i) {
        cin >> a[i];
        if (a[1] != a[i]) f = 0;
    }
    if (f) cout << "-1\n";
    else {
        sort(a+1,a+1+2*n);
        for (int i = 1; i <= 2*n; ++i) cout << a[i] << ' ';
        cout << '\n';
    }
    return 0;
}