//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
st 是 stack<int>，存每个未匹配左括号的染色值（0 或 1）
遇到 ( 左括号
最外层括号标记 1。
内层括号标记 !栈顶 = 与它父亲相反。
遇到 ) 右括号：
输出栈顶（即与该右括号配对的左括号的标记）。
弹出该标记。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n;
string s;
stack<int> st;
int main() {
    fast;
    cin >> n >> s;
    for (char c : s) {
        if (c == '(') {
            if (st.empty()) st.push(1);//栈空：这是最外层，标记 1
            else st.push(!st.top());//非空：取反栈顶（0↔1 交替）
            cout << st.top();//输出当前左括号的标记
        }
        else { cout << st.top(); st.pop(); }
    }
    return 0;
}