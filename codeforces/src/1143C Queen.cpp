//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
读入 n 个节点，每个节点 i（从 1 到 n）对应一对输入 a, b。
b 为 0（!b）时触发标记：
若 a != -1，把 cnt[a] 置 1（标记节点 a）。
把 cnt[i] 置 1（标记当前节点 i）
遍历所有节点，输出所有 cnt[i] == 0（未被标记）的节点编号，用空格分隔。
若一个都没有（x == 0），输出 -1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

constexpr int N = 1e5+5;
int n, cnt[N];
int main() {
    fast;
    cin >> n;
    rep(i,n) {
        int a, b; cin >> a >> b;
        if (!b) {
            if (a != -1) cnt[a] = 1;
            cnt[i] = 1;
        }
    }
    int x = 0;
    rep(i,n) {
        if (!cnt[i]) {
            if (x) cout << ' ';
            cout << i;
            x++;
        }
    }
    if (!x) cout << "-1";
    return 0;
}