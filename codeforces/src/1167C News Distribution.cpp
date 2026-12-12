//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
f[]：并查集。
a[]：记录每个根所属集合的大小
标准并查集，无按大小合并（直接 y 挂到 x 下）
一共 m 组，每组人数 x。
组内第一个人是 y（记为 y2），后续每个成员都与 y2 合并 → 组内所有人并入同一集合。
关键：整组都以"第一个成员 y2"为锚点合并，从而同一组的所有人都连通。
效果：所有在同一组里出现过的人会被合并到同一个并查集
第一次遍历：统计每个根 find(i) 对应的集合人数 a[root]++。
第二次遍历：对每个人 i，输出 a[find(i)]，即他所在集合的总人数
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 5e5+1;
int f[N];
int find(int x) { return x == f[x] ? x : f[x] = find(f[x]); }
void merge(int x, int y) {
    x = find(x), y = find(y);
    if (x != y) f[y] = x;//把 y 的根并到 x 的根
}

int n, m, a[N];
int main() {
    fast;
    cin >> n >> m;
    rep(i,n) f[i] = i;
    rep(i,m) {
        int x, y; cin >> x;//读第 i 组的人数 x
        if (!x) continue;//人数为0(空组)跳过
        cin >> y;//组内第一个成员 y
        int y2 = y;
        for (int j = 2; j <= x; j++) { cin >> y; merge(y2, y); }//读组内后续成员 把该成员和第1个成员 y2 合并
    }
    rep(i,n) a[find(i)]++;
    rep(i,n) cout << a[find(i)] << ' ';
    return 0;
}