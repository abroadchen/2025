//
// Created by Psy.C on 2026/12/6.
//

/**
真正学会的起点..
条件判断用的是 c2 的旧值：若旧值非 0（说明有 2），进入分支；同时 c2 已经减了 1（相当于"已经用掉了一个 2"）。
若旧的 c2 是 0（没有 2），则不进入，且 c2 变成 -1（但不会再用它了）。
这是一个利用后缀自减"同时判断 + 消耗一个 2"的精妙（但稍晦涩）写法。

进入分支后，意味着：先消耗掉一个 2，而且这个 2 一定要放最前面（字典序最大的第一位）
输出那独立的一个 2（字典序最大，放开头）
c1-- 同样：用旧值判断——若还有 1，进入；同时消耗掉一个 1。
先 while(c2--) cout << "2 "; 把剩下的所有 2 一口气全部输出，然后 while(c1--) cout << "1 "; 把剩下的所有 1 全部输出。
若进入外层但 c1 为 0（没有 1），则把剩下的所有 2 全输出。整体就是 2 2 2 ... 2
若刚开始就没有 2，则把全部 1 输出：1 1 ... 1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, c1, c2;
int main() {
    fast;
    cin >> n;
    while(n--) {
        int a; cin >> a;
        a == 1 ? c1++ : c2++;
    }
    if (c2--) {
        cout << "2 ";
        if (c1--) {
            cout << "1 ";
            while (c2--) cout << "2 ";
            while (c1--) cout << "1 ";
        }
        else { while (c2--) cout << "2 "; }
    }
    else { while (c1--) cout << "1 "; }
    return 0;
}