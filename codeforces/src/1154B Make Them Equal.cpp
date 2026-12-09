//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
a[]：原始数组；c[]：去重后的不同值；x 与不同值个数相关。
while (cin >> n)：多组数据（读到 EOF）
读入并排序；c[0] 存最小值，t 从 1 开始记录不同值个数
双指针去重：j 后移，发现新值就存入 c[t]，t++。若不同值超过 4 个提前 break。
注：这步去重后 c[] 存的是排序后所有互不相同的值
x = t - 2 表示"不同值个数减 2"。
若 x>2（不同值 >4 个）：不可能，输出 -1。
x==0（不同值恰 2 个？即数组已经是等差的两种情况之一）：输出 0（数组已经满足条件，无需操作）
x==1（不同值恰 3 个）：判断这三个数 c[0], c[1], c[2] 可否成为等差数列。
若 c[2]+c[0] 为奇数（无法用整数中项）：输出 c[2]-c[0]（把最大减到与最小对齐）。
否则若三数 c[0] < c[1] < c[2] 满足 c[1] 是中项时，输出 c[2]-中项。
这里的判断逻辑其实是"是否恰好把中间那个值改成均值"。
x==2（不同值恰 4 个）：要构成等差数列需满足 c[0], c[1], c[2], c[3] 中，(c[0]+c[3])/2 == c[1]（或中项），否则 -1；可行则输出 c[3]-c[1]
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 101;
int n, a[N], b[N], c[5], x;
int main() {
    fast;
    int i, j, t;
    while (cin >> n) {
        j = 0; t = 1;
        for (i = 0; i < n; i++) cin >> a[i];
        sort(a,a+n);
        i = 0; c[0] = a[0];
        while (i <= n-1) {
            if (a[i] != a[++j]) {
                i = j;
                c[t++] = a[i];
                if (t > 4) break;
            }
        }
        x = t-2;
        if (x > 2) cout << "-1\n";
        else if (x == 0) cout << "0\n";
        else if (x == 1) {
            if ((c[x]+c[0])%2 != 0) cout << c[x]-c[0] << '\n';
            else cout << c[x]-(c[x]+c[0])/2 << '\n';
        } else {
            if ((c[x]+c[0])%2 != 0 || (c[x]+c[0])/2 != c[1]) cout << "-1\n";
            else cout << c[x]-c[1] << '\n';
        }
    }
    return 0;
}