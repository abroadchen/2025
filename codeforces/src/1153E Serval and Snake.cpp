//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
向评测程序输出查询 ? a1 b1 a2 b2，表示询问以 (a1,b1) 为左上、(a2,b2) 为右下的矩形。
读回整数，返回其最低位（&1）‍，即奇偶性，作为后续二分依据
在第 x 行上，用二分找该行某特殊点所在的列。
查询整行 (x, l) - (x, mid) 这一小段列区间。
若该区间内点数为奇数（ask 返回 1），说明目标在这半边，r=mid；否则 l=mid+1。
收敛到 l 即目标列
在第 x 列上，用二分找该列某特殊点所在的行。逻辑与 f1 对称（查询列区间）。
res 存找到的两个点（或候选），cnt 计数。
逐行 i：查询整行 (i,1)-(i,n)，若该行内有奇数关系（返回 1），说明这一行含有特殊点，记录坐标 (i, f1(i))（用 f1 找到具体列）
若没有一整行返回奇数（说明两个棋子在同一行），则改为逐列查询。
第一列命中：记录 (f2(i), i)（f2 找行）。
第二列命中：行取 res[0].first（与第一点同行的行号），列取当前 i。
输出最终两个棋子的坐标，以 ! x1 y1 x2 y2 结束。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define mid ((l+r)>>1)
#define ii pair<int,int>
using namespace std;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
inline int ask(int a1, int b1, int a2, int b2) {
    cout << "? " << a1 << ' ' << b1 << ' ' << a2 << ' ' << b2 << endl;
    return rd()&1;
}

int n;
inline int f1(int x) {
    int l = 1, r = n;
    while (l < r) {
        if (ask(x,l,x,mid)) r = mid;
        else l = mid+1;
    }
    return l;
}
inline int f2(int x) {
    int l = 1, r = n;
    while (l < r) {
        if (ask(l,x,mid,x)) r = mid;
        else l = mid+1;
    }
    return l;
}

ii res[4];
int cnt;
int main() {
    fast;
    cin >> n;
    rep(i,n) if (ask(i,1,i,n)) res[cnt++] = {i,f1(i)};
    if (!cnt) {
        rep(i,n) if (ask(1,i,n,i)) {
            if (!cnt) res[cnt++] = {f2(i),i};
            else res[cnt++] = {res[0].first,i};
        }
    }
    cout << "! " << res[0].first << ' ' << res[0].second << ' ' << res[1].first << ' ' << res[1].second << endl;
    return 0;
}