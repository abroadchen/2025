//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
a[i]：位置 i 存储其原始值、以及链表前驱 l 和后继 r。
b[i]：把 (值, 下标) 单独取出，按值降序排，保证每次先处理最大值
读入 n、k 和每个位置的值；初始化双向链表（l=i-1，r=i+1）；同时存到 b 并降序排序
top 指向当前值降序里还"未被占领"的最大值。若那个位置已 vis，跳过。
取该最大值位置 s，占领它并把 ans 设为当前玩家（cnt 奇数为玩家1，偶数为玩家2）。
向左连续走 k 步（用链表前驱 l），向右走 k 步，都设为同玩家、标 vis。
最后 a[L].r = R; a[R].l = L 把占领区间左右两端重新连接（L、R 已被循环推进到区间外边），实现链表的区间删除。
cnt++ 切换玩家
按位置顺序输出每个位置属于的玩家编号（1 或 2）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+5;
struct node { int l, r, num; } a[N];
struct node2 { int num, idx; } b[N];
bool cmp(node2 x, node2 y) { return x.num > y.num; }

int n, k, ans[N];
bool vis[N];
int main() {
    fast;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> a[i].num;
        a[i].l = i-1; a[i].r = i+1;
        b[i].idx = i; b[i].num = a[i].num;
    }
    sort(b+1, b+1+n, cmp);
    int top = 1, cnt = 1;
    while (top <= n) {
        while (vis[b[top].idx]) top++;
        int s = b[top].idx, L = a[s].l, R = a[s].r;
        vis[s] = 1;
        ans[s] = cnt%2 == 0 ? 2 : 1;
        for (int i = 1; i <= k && L > 0; i++) {
            ans[L] = cnt%2 == 0 ? 2 : 1;
            vis[L] = 1; L = a[L].l;
        }
        for (int i = 1; i <= k && R <= n; i++) {
            ans[R] = cnt%2 == 0 ? 2 : 1;
            vis[R] = 1; R = a[R].r;
        }
        a[L].r = R; a[R].l = L;
        cnt++;
    }
    for (int i = 1; i <= n; i++) cout << ans[i];
    return 0;
}