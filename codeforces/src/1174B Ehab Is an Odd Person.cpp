//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
c1:偶数个数;c2:奇数个数;
用 a[i]%2 判断奇偶（负数也能正确判断奇偶）
若序列同时含有奇数和偶数(c1 && c2),那么任意两个数都能通过"奇↔偶"间接交换 → 序列可以任意重排 → 为得到字典序最小,直接升序排序;
若序列全为奇数或全为偶数(c2==0 或 c1==0),则任何两个数都无法交换 → 序列固定,不能重排 → 保持原序,不排序。
遍历输出前 n-1 个并带空格;
最后一个单独输出不跟空格,再换行;
这是避免"行尾多余空格"的常见输出写法。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 1e5+10;
ll a[N];
int main() {
    fast;
    int n;
    while(cin>>n) {
        int c1 = 0, c2 = 0;
        for (int i = 0; i < n; i++) {
            cin >> a[i];
            if (a[i]%2 == 0) c1++; else c2++;
        }
        if (c2 && c1) sort(a,a+n);
        for (int i = 0; i < n-1; i++) cout << a[i] << ' ';
        cout << a[n-1] << '\n';
    }
    return 0;
}