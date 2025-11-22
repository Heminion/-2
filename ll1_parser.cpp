#include <iostream>
<parameter name="text">#include <iostream>
#include <stack>
#include <string>
#include <map>
#include <set>
using namespace std;

// 文法产生式编号
// 1: E -> TA
// 2: A -> +TA
// 3: A -> -TA
// 4: A -> ε
// 5: T -> FB
// 6: B -> *FB
// 7: B -> /FB
// 8: B -> ε
// 9: F -> (E)
// 10: F -> num

// 预测分析表
map<pair<char, char>, int> predictTable;

// 初始化预测分析表
void initPredictTable() {
    // E的产生式
    predictTable[{'E', 'n'}] = 1;  // E -> TA
    predictTable[{'E', '('}] = 1;  // E -> TA
    
    // A的产生式
    predictTable[{'A', '+'}] = 2;  // A -> +TA
    predictTable[{'A', '-'}] = 3;  // A -> -TA
    predictTable[{'A', ')'}] = 4;  // A -> ε
    predictTable[{'A', '$'}] = 4;  // A -> ε
    
    // T的产生式
    predictTable[{'T', 'n'}] = 5;  // T -> FB
    predictTable[{'T', '('}] = 5;  // T -> FB
    
    // B的产生式
    predictTable[{'B', '*'}] = 6;  // B -> *FB
    predictTable[{'B', '/'}] = 7;  // B -> /FB
    predictTable[{'B', '+'}] = 8;  // B -> ε
    predictTable[{'B', '-'}] = 8;  // B -> ε
    predictTable[{'B', ')'}] = 8;  // B -> ε
    predictTable[{'B', '$'}] = 8;  // B -> ε
    
    // F的产生式
    predictTable[{'F', '('}] = 9;  // F -> (E)
    predictTable[{'F', 'n'}] = 10; // F -> num
}

// 根据产生式编号返回产生式右部（逆序，用于入栈）
string getProduction(int prodNum) {
    switch(prodNum) {
        case 1: return "AT";      // E -> TA
        case 2: return "AT+";     // A -> +TA
        case 3: return "AT-";     // A -> -TA
        case 4: return "";        // A -> ε
        case 5: return "BF";      // T -> FB
        case 6: return "BF*";     // B -> *FB
        case 7: return "BF/";     // B -> /FB
        case 8: return "";        // B -> ε
        case 9: return ")E(";     // F -> (E)
        case 10: return "n";      // F -> num
        default: return "";
    }
}

// 打印栈内容（从栈底到栈顶）
string stackToString(stack<char> s) {
    string result = "";
    stack<char> temp;
    
    // 将栈内容转移到临时栈
    while (!s.empty()) {
        temp.push(s.top());
        s.pop();
    }
    
    // 从临时栈读取（即从原栈底到栈顶）
    while (!temp.empty()) {
        result += temp.top();
        temp.pop();
    }
    
    return result;
}

// LL(1)语法分析
void ll1Parse(string input) {
    // 初始化预测分析表
    initPredictTable();
    
    // 在输入串末尾添加结束符
    input += "$";
    
    // 初始化分析栈
    stack<char> parseStack;
    parseStack.push('$');  // 栈底符号
    parseStack.push('E');  // 开始符号
    
    int ip = 0;  // 输入指针
    
    while (true) {
        char X = parseStack.top();  // 栈顶符号
        char a = input[ip];         // 当前输入符号
        
        // 输出当前状态
        cout << stackToString(parseStack) << "\t";
        cout << input.substr(ip) << "\t";
        
        if (X == '$' && a == '$') {
            // 分析成功
            cout << "accept" << endl;
            break;
        }
        else if (X == a) {
            // 栈顶终结符与输入匹配
            cout << "match" << endl;
            parseStack.pop();
            ip++;
        }
        else if (X == 'n' && a == 'n') {
            // num匹配
            cout << "match" << endl;
            parseStack.pop();
            ip++;
        }
        else if (predictTable.find({X, a}) != predictTable.end()) {
            // 查表，使用产生式
            int prodNum = predictTable[{X, a}];
            cout << prodNum << endl;
            
            parseStack.pop();
            string prod = getProduction(prodNum);
            
            // 将产生式右部逆序入栈（ε不入栈）
            for (int i = 0; i < prod.length(); i++) {
                parseStack.push(prod[i]);
            }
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
    
    ll1Parse(input);
    
    return 0;
}
