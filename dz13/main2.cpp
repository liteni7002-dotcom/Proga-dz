// // 2. Задана строка, содержащая скобки " ( , ) , { , }".
// // Проверить баланс скобок (для каждой открывающейся
// скобки должна быть закрывающаяся скобка такого же вида)
// // (для решения использовать контейнерный класс stack)
#include <iostream>
#include <string>
#include <stack>

int main(){
    std::stack<wchar_t> st;
    bool balance = true;
    std::wstring text;
    std::wcin >> text;

    for(wchar_t symbol : text){
        if (symbol=='(' ||symbol=='{'){
            st.push(symbol);
        }else if(symbol==')'){
            if(st.empty()){
                balance = false;
                break;
            }
            if(st.top()!='('){
                balance = false;
                break;
            }
            st.pop();
        }else if(symbol=='}'){
            if(st.empty()){
                balance = false;
                break;
            }
            if(st.top()!='{'){
                balance = false;
                break;
            }
            st.pop();
        }
    }

    if(balance){
        std::cout << "Есть баланс";
        return 0;
    }
    std::cout << "Нет баланса";
}
