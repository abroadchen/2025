//
// Created by Psy.C on 2026/12/16.
//

/**
真正学会的起点..
按 x1 排序后，用 i, j 两个指针维护一个"连续覆盖到最右侧 mx"的区间。
mx = 当前合并段的最大 x2。
内层 while：只要下一个矩形 a[j].x1 仍落在 mx 左边（即与当前段在 x 方向有重叠），就把它并入段、更新 mx=max(mx,a[j].x2)，j 后移——尽可能向右扩展连续覆盖。
当遇到 a[j].x1 >= mx：说明从 mx 到 a[j].x1 之间是一段 x 方向的真空走廊（没有任何矩形横跨），可以在这里划一条竖直切割线。
于是把左右两部分分开递归：solve(l, j-1)（左侧矩形）与 solve(j, r)（右侧矩形），两者都合法则整体可切，f=1
与竖切完全对称：按 y1 排序，维护连续下边界的最大 y2，找一条 y 方向的真空走廊，横切一刀，左右（上下）递归。
根调用判断整体能否被完全切分
由于矩形互不重叠，若存在一条贯穿整个子区域且不穿过任何矩形内部的线，则在它处切分是必要且充分的划分。
每次递归只找第一条可行分割线，切分后递归处理两侧。因为分割线唯一性，只要找到一条就从该处拆，正确。
只要 x 或 y 任意一个方向能成功切分，即可（f |=）
solve(l,j-1)&solve(j,r)	两侧递归都成功才整体可切
*/
#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1001;
struct node { int x1, y1, x2, y2; } a[N];
bool cmp(node i, node j) { return i.x1 < j.x1; }
bool cmp2(node i, node j) { return i.y1 < j.y1; }

bool solve(int l, int r) {
    if (l == r) return 1;
    bool f = 0;
    sort(a+l,a+r+1,cmp);
    int mx = a[l].x2;
    for (int i = l, j = l; i < r; ++i) {
        while (j < r && a[j].x1 < mx) { mx = max(mx, a[j].x2); ++j; }
        if (a[j].x1 >= mx) { f |= solve(l,j-1)&solve(j,r); break; }
    }
    if (f) return 1;
    sort(a+l,a+r+1,cmp2);
    int my = a[l].y2;
    for (int i = l, j = l; i < r; ++i) {
        while (j < r && a[j].y1 < my) { my = max(my, a[j].y2); ++j; }
        if (a[j].y1 >= my) { f |= solve(l,j-1)&solve(j,r); break; }
    }
    return f;
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int main() {
    int n = rd();
    for (int i = 1; i <= n; ++i) {
        a[i].x1 = rd(), a[i].y1 = rd(), a[i].x2 = rd(), a[i].y2 = rd();
    }
    if (solve(1,n)) fputs("YES", stdout); else fputs("NO", stdout);
    return 0;
}