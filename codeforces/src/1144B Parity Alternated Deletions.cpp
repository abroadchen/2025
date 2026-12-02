//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
读入 n 个数，ans 累加所有数（总和的初始值）。
奇数存入 o，偶数存入 e。
ranges::sort(o); ranges::sort(e); 把奇数组、偶数组分别升序排序
tag = true 表示奇数个数更多，先移除奇数；否则先移除偶数。
t1、t2 分别指向奇数组、偶数组的最大元素下标（因为排过序，末尾是最大值）
循环里：
当前若轮到移除奇数：从奇数组去掉当前最大元素 o[t1]，并从 ans 中扣除，t1--。
当前若轮到移除偶数：去掉偶数组最大元素 e[t2]，扣除，t2--。
每次操作后翻转 tag，实现奇偶交替取。
某一组被取空（t1<0 或 t2<0）时跳出当前这步，直到两组都无法再取（最终 break 发生在某一格抽空的那一组继续被抽时）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

int n, ans;
vector<int> o,e;
signed main() {
    fast;
    cin >> n;
    for (int i = 1, x; i <= n; i++) {
        cin >> x; ans += x;
        if (x&1) o.push_back(x); else e.push_back(x);
    }
    ranges::sort(o); ranges::sort(e);
    bool tag = o.size() > e.size();
    int t1 = o.size()-1, t2 = e.size()-1;
    while (1) {
        if (tag) {
            if (t1 < 0) break;
            ans -= o[t1]; t1--;
        }
        if (!tag) {
            if (t2 < 0) break;
            ans -= e[t2]; t2--;
        }
        tag = !tag;
    }
    cout << ans;
    return 0;
}