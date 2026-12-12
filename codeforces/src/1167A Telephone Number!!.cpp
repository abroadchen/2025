//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
cin.peek()：只看当前输入流里下一个字符（不消费）。
条件 cin.peek() != '8'：下一个字符不是 '8'。
且 n >= 11：当前剩余长度还够 11。
循环体：cin.get() 消费掉当前这个非 '8' 的字符，n--（剩余长度减一）。
效果：不断从字符串头部吃掉非 '8' 的字符，直到遇到 8 或剩余不足 11 个。
cin >> s; 在循环之后——它是一个"占位/清理"语句，把读走之后剩下的字符串读掉，确保下一组数据头对齐（同时它的值根本没被用到，纯形式）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int T, n;
string s;
int main() {
    fast;
    cin >> T;
    while(T--) {
        cin >> n; cin.get();
        while (cin.peek() != '8' && n >= 11) { cin.get(); n--; }
        if (n >= 11) cout << "YES" << endl; else cout << "NO" << endl;
        cin >> s;
    }
    return 0;
}