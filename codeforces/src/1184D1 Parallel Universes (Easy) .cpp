//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
在位置 x 前插入一个新元素。
若插入位置 x <= k（插入在特殊元素之前 或正好在其位置），则特殊元素 k 后移一位：k++。
无论哪种，元素总数 n 都 +1
删除下标为 x 的元素（删除它前面的 x 个 + 这个）。
若 x < k（被删元素在特殊元素之前）：特殊元素下标后移退位：k -= x，总数 n -= x。
若 x >= k（被删元素在特殊元素位置或之后）：剩下的元素是后面的一部分，n = x（保留后 x 个）
每步输出更新后的 n 和 k
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, k, m, t;
bool f;
int main() {
    fast;
    cin >> n >> k >> m >> t;
    for (int i = 1, x; i <= t; i++) {
        cin >> f >> x;
        if (f == 1) {
            if (x <= k) { n++; k++; } else n++;
        } else {
            if (x < k) { n = n-x; k = k-x; } else n = x;
        }
        cout << n << ' ' << k << '\n';
    }
    return 0;
}