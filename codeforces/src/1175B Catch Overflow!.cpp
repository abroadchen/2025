//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
每层单独统计 add 次数,最后 end 时用乘法把它乘以该层循环次数累加进总结果。但每层的某一个 a[t] 可能本身就超过 2^32,所以 add 时判一次、end 合并时判一次

*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

constexpr int N = 1e5+5;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}

int n, a[N], b[N], t, x;
string s;
bool f;
signed main() {
    n = rd(); x = 1ll<<32ll;
    while (n--) {
        cin >> s;
        if (f) continue;//已溢出,后面语句只读不处理
        if (s == "for") b[++t] = rd();//遇到 for:栈顶压入循环次数
        else if (s == "add") {
            a[t]++;//当前层 add 次数 +1
            if (a[t] >= x) f = 1;//超过 2^32 → 溢出
        } else {//遇到 end
            a[t-1] += a[t]*b[t], a[t] = 0;//把当前层累加结果乘循环次数,并入上层
            t--;//出栈
            if (a[t] >= x) f = 1;
        }
    }
    if (f) cout << "OVERFLOW!!!"; else write(a[0]);
    return 0;
}