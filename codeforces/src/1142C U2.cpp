//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
定义点结构（x, y 坐标），支持 < 排序：先按 x、再按 y 字典序排序
cross 计算向量叉积。叉积符号判定点的转向：>0 左转（逆时针），<0 右转（顺时针），=0 共线
先排序（按 x，再按 y）；
从左到右扫一遍，用 cross >= 0 判断除去右转/共线的点，只保留 "左转" 的点，构造出下凸壳；
叉积 >= 0 表示不满足严格左转（即右转或共线的点会被弹出 m--），从而得到凸多边形的顶点序列
坐标变换 y - x*x：将点 (x, y) 变换为 (x, y - x²)。这一变换常把"抛物线上的斜率/切线问题"化成"变换后点集的凸包边数"问题。
求出凸包顶点数 t 后：
若 b[0].x == b[1].x（凸包第一条边是竖直边），t-- 去掉一个点；
最后输出 t-1，得到凸包边的条数（即最终答案）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 1e6+10;
struct node {
    ll x, y;
    bool operator<(const node &o) const {
        return x - o.x < 0 || (x - o.x == 0 && y - o.y < 0);
    }
} a[N], b[N];
typedef node Vec;
Vec operator-(Vec x, Vec y) { return {x.x - y.x, x.y - y.y}; }
ll cross(Vec x, Vec y) { return x.x * y.y - x.y * y.x; }
int convexhull(node *p, int n, node *ch) {
    sort(p,p+n);
    int m = 0;
    for (int i = 0; i < n; i++) {
        while (m > 1 && cross(ch[m-1]-ch[m-2],p[i]-ch[m-2]) >= 0) m--;
        ch[m++] = p[i];
    }
    return m;
}

int n;
int main() {
    fast;
    cin >> n;
    for (int i = 0; i < n; i++) { ll x, y; cin >> x >> y; a[i] = {x,y-x*x}; }
    int t = convexhull(a,n,b);
    if (b[0].x == b[1].x) t--;
    cout << t-1;
    return 0;
}