//
// Created by Psy.C on 2026/12/8.
//

/**
真正学会的起点..
x&1 是按位与运算，取 x 的最后一位二进制位。若 x 是奇数则 x&1==1，偶数则 x&1==0。
所以 a[x&1]++：奇数就 a[1]++，偶数就 a[0]++。
最后 a[0]= 第一批偶数个数，a[1] = 第一批奇数个数
同理读入第二批 m 个数，得到 b[0]（偶数个数）、b[1]（奇数个数）。
一个合法配对必须是一奇数 + 一偶数。
用第一批的偶数去配第二批的奇数：最多能配 min(a[0], b[1]) 对。
用第一批的奇数去配第二批的偶数：最多能配 min(a[1], b[0]) 对。
两组配对互不冲突（偶数来源不同），加起来即最大配对数
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

int a[2], b[2], x, n, m;
int main() {
    fast;
    cin >> n >> m;
    rep(i,n) { cin >> x; a[x&1]++; }
    rep(i,m) { cin >> x; b[x&1]++; }
    cout << min(a[0],b[1])+min(a[1],b[0]) << '\n';
    return 0;
}