//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
读入三种食物库存。
每周消耗：a 吃 3 次（第1/4/7天），b 吃 2 次（第2/6天），c 吃 2 次（第3/5天）。
完整周数上限 = min(a/3, b/2, c/2)，因为每完整周每种食物的消耗比是 3:2:2
扣除这些完整周消耗后的剩余库存。
ans *= 7：把完整周数换算成天数（每周 7 天）。
ans<<1 即 ans*2
枚举从周内第 i 天开始剩余库存能撑的天数 ts。
循环模拟每天：第 1/4/7 天吃 a，第 2/6 天吃 b，第 3/5 天吃 c。
若某种食物库存不足（ta--==0 等），则 break。
d 从 i 开始按周循环（d=8 回归 1），ts 计数天数。
取所有起点中最大额外天数存到 mx
输出总天数 = 完整周数天数 + 额外天数
*/
#include <bits/stdc++.h>
#define ll long long
using namespace std;

template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}
template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}

ll a, b, c, ans, mx;
int main() {
    read(a), read(b), read(c);
    ans = min(a/3,min(b/2,c/2));
    a -= 3*ans, b -= ans<<1, c -= ans<<1; ans *= 7;
    for (int i = 1; i <= 7; ++i) {
        ll ta = a, tb = b, tc = c, ts = 0;
        int d = i;
        while (1) {
            if (d==1 || d==4 || d==7) { if (ta-- == 0) break; }
            else if (d==2 || d==6) { if (tb-- == 0) break; }
            else if (tc-- == 0) break;
            ++d, ++ts;
            if (d == 8) d = 1;
        }
        mx = max(mx, ts);
    }
    write(ans+mx), putchar('\n');
    return 0;
}