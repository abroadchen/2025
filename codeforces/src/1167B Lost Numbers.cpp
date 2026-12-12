//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
Lost 的咒语数字序列
交互题格式：? i j 询问第 i 和第 j 个位置上的数字乘积，交互器返回该乘积，读入到 a/b/c/d。
覆盖了相邻对：
(1,2)，(2,3)，(4,5)，(5,6)
只用 4 次查询就获取足够信息来唯一确定排列
6 个数字全排列共 720 种。
对每种排列 v，检查 4 个条件：v[0]·v[1]==a、v[1]·v[2]==b、v[3]·v[4]==c、v[4]·v[5]==d。
通过 4 个乘积约束能唯一锁定正确排列（因为 720 种中只有一种满足全部 4 个乘积）。
一旦找到，cout << "! " 输出完整排列并 break。
ranges::next_permutation(v).found：
C++20 的 std::ranges::next_permutation，返回结果含 .found（是否还有下一个排列）。
循环直到下一个排列不存在 found == false 时退出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

vector v {4,8,15,16,23,42};
int a, b, c, d;
int main() {
    fast;
    cout << "? 1 2" << endl; cin >> a;
    cout << "? 2 3" << endl; cin >> b;
    cout << "? 4 5" << endl; cin >> c;
    cout << "? 5 6" << endl; cin >> d;
    do {
        if (v[0]*v[1] == a && v[1]*v[2] == b && v[3]*v[4] == c && v[4]*v[5] == d) {
            cout << "! ";
            for (auto it : v) cout << it << ' ';
            break;
        }
    } while (ranges::next_permutation(v).found);
    cout << endl;
    return 0;
}