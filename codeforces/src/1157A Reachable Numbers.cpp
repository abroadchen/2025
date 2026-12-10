//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
N=11：用来开数组 n[0..9]（下标 0–9），宽度足够。
m: 当前数；ans: 累计步数（答案）；n[]: 记录各数字出现次数（实际用下标 0–9，其中 n[1..9] 是目标）
读入 m，ans++：把初始状态 m 算作第 1 步（答案从 1 开始计数）。
若 m<10（一位数），用 n[m]++ 记录数字 m 出现
循环继续的条件：9 个数字中只要还有任意一个没出现过（即对应 n[i]==0），就继续

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 11;
ll m, ans, n[N];
int main() {
    fast;
    cin >> m; ans++;
    if (m < 10) n[m]++;
    while (n[1]==0||n[2]==0||n[3]==0||n[4]==0||n[5]==0||n[6]==0||n[7]==0||n[8]==0||n[9]==0) {
        m++; ans++;//自增一步，步数 +1
        while (m%10 == 0) m/=10;//每次自增后要把末尾的 0 清掉。
        if (m < 10) n[m]++;//清 0 后，若 m 变成一位数（m<10），则记录该数字出现。
    }
    cout << ans;
    return 0;
}