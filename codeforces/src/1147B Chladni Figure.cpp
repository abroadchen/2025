//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
l：环上的点数（模长）。
n：区间个数。
ds：存储所有区间（每条边用 (u,v) 表示，且保证 u<v）。
t：临时容器，用于存旋转后的结果
读入 n 个区间 (u,v)。
swap 保证每条边都是 u < v（把无向边规范化为有序对）。
全部排序
对所有满足 l % i == 0 的 i（即 i 是 l 的因数，不含 i=l 本身）进行测试。
含义：环被按长度为 i 的步长进行循环旋转（rotation by step i）‍。只有 i 整除 l 时，步长为 i 的旋转才是"完整周期"，会映射回自身——这是判断该旋转是否有意义的条件
把每条边的两个端点都向右（高地址方向）移动 i 个位置：(u+i-1)%l + 1 是一个从 1 开始、模 l 的循环平移公式。
(u+i-1)%l + 1 等价于：把 u 映射到 (u-1+i) % l + 1，即整体平移 i 格、绕回。
平移后若 x > y 再 swap，保持有序对规范。
得到旋转后的边集 t
排序后与原始 ds 比较。
若相等 → 说明旋转 i 格后边集与原来完全相同（图在旋转下不变），输出 Yes 并结束
所有候选 i 都试过仍无匹配，输出 No
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1; i<=n; i++)
#define ii pair<int,int>
using namespace std;

int l, n;
vector<ii> ds, t;
int main() {
    fast;
    cin >> l >> n;
    rep(i,n) {
        int u, v; cin >> u >> v;
        if (u > v) swap(u, v);
        ds.emplace_back(u, v);
    }
    ranges::sort(ds);
    rep(i,l-1) if (l%i == 0) {
        t.clear();
        for (auto [u,v] : ds) {
            int x = (u+i-1)%l+1, y = (v+i-1)%l+1;
            if (x > y) swap(x,y);
            t.emplace_back(x,y);
        }
        ranges::sort(t);
        if (ds == t) { cout << "Yes\n"; return 0; }
    }
    cout << "No";
    return 0;
}