#include <iostream>
#include <stack>
#include <string>
#include <map>
#include <vector>
using namespace std;

// 文法产生式编号
// 0: E' -> E
// 1: E -> E+T
// 2: E -> E-T
// 3: E -> T
// 4: T -> T*F
// 5: T -> T/F
// 6: T -> F
// 7: F -> (E)
// 8: F -> num

// LR(1)分析表的动作类型
enum ActionType { SHIFT, REDUCE, ACCEPT, ERROR };

struct Action {
    ActionType type;
    int value;  // 对于SHIFT是状态号，对于REDUCE是产生式编号
    
    Action() : type(ERROR), value(-1) {}
    Action(ActionType t, int v) : type(t), value(v) {}
};

// LR(1)分析表
map<pair<int, char>, Action> actionTable;  // ACTION表
map<pair<int, char>, int> gotoTable;       // GOTO表

// 产生式信息
struct Production {
    char left;      // 产生式左部
    string right;   // 产生式右部
    int length;     // 产生式右部长度
};

vector<Production> productions;

// 初始化产生式
void initProductions() {
    productions.push_back({'S', "E", 1});      // 0: E' -> E
    productions.push_back({'E', "E+T", 3});    // 1: E -> E+T
    productions.push_back({'E', "E-T", 3});    // 2: E -> E-T
    productions.push_back({'E', "T", 1});      // 3: E -> T
    productions.push_back({'T', "T*F", 3});    // 4: T -> T*F
    productions.push_back({'T', "T/F", 3});    // 5: T -> T/F
    productions.push_back({'T', "F", 1});      // 6: T -> F
    productions.push_back({'F', "(E)", 3});    // 7: F -> (E)
    productions.push_back({'F', "n", 1});      // 8: F -> num
}

// 初始化LR(1)分析表
void initLR1Table() {
    // 状态0
    actionTable[{0, 'n'}] = Action(SHIFT, 5);
    actionTable[{0, '('}] = Action(SHIFT, 4);
    gotoTable[{0, 'E'}] = 1;
    gotoTable[{0, 'T'}] = 2;
    gotoTable[{0, 'F'}] = 3;
    
    // 状态1
    actionTable[{1, '+'}] = Action(SHIFT, 6);
    actionTable[{1, '-'}] = Action(SHIFT, 7);
    actionTable[{1, '$'}] = Action(ACCEPT, 0);
    
    // 状态2
    actionTable[{2, '+'}] = Action(REDUCE, 3);
    actionTable[{2, '-'}] = Action(REDUCE, 3);
    actionTable[{2, '*'}] = Action(SHIFT, 8);
    actionTable[{2, '/'}] = Action(SHIFT, 9);
    actionTable[{2, ')'}] = Action(REDUCE, 3);
    actionTable[{2, '$'}] = Action(REDUCE, 3);
    
    // 状态3
    actionTable[{3, '+'}] = Action(REDUCE, 6);
    actionTable[{3, '-'}] = Action(REDUCE, 6);
    actionTable[{3, '*'}] = Action(REDUCE, 6);
    actionTable[{3, '/'}] = Action(REDUCE, 6);
    actionTable[{3, ')'}] = Action(REDUCE, 6);
    actionTable[{3, '$'}] = Action(REDUCE, 6);
    
    // 状态4
    actionTable[{4, 'n'}] = Action(SHIFT, 5);
    actionTable[{4, '('}] = Action(SHIFT, 4);
    gotoTable[{4, 'E'}] = 10;
    gotoTable[{4, 'T'}] = 2;
    gotoTable[{4, 'F'}] = 3;
    
    // 状态5
    actionTable[{5, '+'}] = Action(REDUCE, 8);
    actionTable[{5, '-'}] = Action(REDUCE, 8);
    actionTable[{5, '*'}] = Action(REDUCE, 8);
    actionTable[{5, '/'}] = Action(REDUCE, 8);
    actionTable[{5, ')'}] = Action(REDUCE, 8);
    actionTable[{5, '$'}] = Action(REDUCE, 8);
    
    // 状态6
    actionTable[{6, 'n'}] = Action(SHIFT, 5);
    actionTable[{6, '('}] = Action(SHIFT, 4);
    gotoTable[{6, 'T'}] = 11;
    gotoTable[{6, 'F'}] = 3;
    
    // 状态7
    actionTable[{7, 'n'}] = Action(SHIFT, 5);
    actionTable[{7, '('}] = Action(SHIFT, 4);
    gotoTable[{7, 'T'}] = 12;
    gotoTable[{7, 'F'}] = 3;
    
    // 状态8
    actionTable[{8, 'n'}] = Action(SHIFT, 5);
    actionTable[{8, '('}] = Action(SHIFT, 4);
    gotoTable[{8, 'F'}] = 13;
    
    // 状态9
    actionTable[{9, 'n'}] = Action(SHIFT, 5);
    actionTable[{9, '('}] = Action(SHIFT, 4);
    gotoTable[{9, 'F'}] = 14;
    
    // 状态10
    actionTable[{10, '+'}] = Action(SHIFT, 6);
    actionTable[{10, '-'}] = Action(SHIFT, 7);
    actionTable[{10, ')'}] = Action(SHIFT, 15);
    
    // 状态11
    actionTable[{11, '+'}] = Action(REDUCE, 1);
    actionTable[{11, '-'}] = Action(REDUCE, 1);
    actionTable[{11, '*'}] = Action(SHIFT, 8);
    actionTable[{11, '/'}] = Action(SHIFT, 9);
    actionTable[{11, ')'}] = Action(REDUCE, 1);
    actionTable[{11, '$'}] = Action(REDUCE, 1);
    
    // 状态12
    actionTable[{12, '+'}] = Action(REDUCE, 2);
    actionTable[{12, '-'}] = Action(REDUCE, 2);
    actionTable[{12, '*'}] = Action(SHIFT, 8);
    actionTable[{12, '/'}] = Action(SHIFT, 9);
    actionTable[{12, ')'}] = Action(REDUCE, 2);
    actionTable[{12, '$'}] = Action(REDUCE, 2);
    
    // 状态13
    actionTable[{13, '+'}] = Action(REDUCE, 4);
    actionTable[{13, '-'}] = Action(REDUCE, 4);
    actionTable[{13, '*'}] = Action(REDUCE, 4);
    actionTable[{13, '/'}] = Action(REDUCE, 4);
    actionTable[{13, ')'}] = Action(REDUCE, 4);
    actionTable[{13, '$'}] = Action(REDUCE, 4);
    
    // 状态14
    actionTable[{14, '+'}] = Action(REDUCE, 5);
    actionTable[{14, '-'}] = Action(REDUCE, 5);
    actionTable[{14, '*'}] = Action(REDUCE, 5);
    actionTable[{14, '/'}] = Action(REDUCE, 5);
    actionTable[{14, ')'}] = Action(REDUCE, 5);
    actionTable[{14, '$'}] = Action(REDUCE, 5);
    
    // 状态15
    actionTable[{15, '+'}] = Action(REDUCE, 7);
    actionTable[{15, '-'}] = Action(REDUCE, 7);
    actionTable[{15, '*'}] = Action(REDUCE, 7);
    actionTable[{15, '/'}] = Action(REDUCE, 7);
    actionTable[{15, ')'}] = Action(REDUCE, 7);
    actionTable[{15, '$'}] = Action(REDUCE, 7);
}

// LR(1)语法分析
void lr1Parse(string input) {
    // 初始化产生式和分析表
    initProductions();
    initLR1Table();
    
    // 在输入串末尾添加结束符
    input += "$";
    
    // 状态栈和符号栈
    stack<int> stateStack;
    stack<char> symbolStack;
    
    stateStack.push(0);  // 初始状态
    
    int ip = 0;  // 输入指针
    
    while (true) {
        int state = stateStack.top();
        char a = input[ip];
        
        // 查找ACTION表
        Action action = actionTable[{state, a}];
        
        if (action.type == SHIFT) {
            // 移进
            cout << "shift" << endl;
            symbolStack.push(a);
            stateStack.push(action.value);
            ip++;
        }
        else if (action.type == REDUCE) {
            // 归约
            cout << action.value << endl;
            
            Production prod = productions[action.value];
            
            // 弹出产生式右部长度个符号和状态
            for (int i = 0; i < prod.length; i++) {
                symbolStack.pop();
                stateStack.pop();
            }
            
            // 将产生式左部压入符号栈
            symbolStack.push(prod.left);
            
            // 查找GOTO表
            int topState = stateStack.top();
            int nextState = gotoTable[{topState, prod.left}];
            stateStack.push(nextState);
        }
        else if (action.type == ACCEPT) {
            // 接受
            cout << "accept" << endl;
            break;
        }
        else {
            // 错误
            cout << "error" << endl;
            break;
        }
    }
}

int main() {
    string input;
    cin >> input;
    
    lr1Parse(input);
    
    return 0;
}
