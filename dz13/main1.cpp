// 1. Задана строка символов. Используя контейнерные классы stack
// и queue определить, является ли заданная строка палиндромом

#include <iterator>
#include <string>
#include <stack>
#include <queue>
#include <iostream>
using namespace std;

int main() {
    string polyndrome = "abob";

    stack<char> polystack;
    queue<char> polyqueue;

    for (char symbol : polyndrome){
        polystack.push(symbol);
        polyqueue.push(symbol);
    }

    bool isPolyndrome = true;

    while (!polystack.empty() && !polyqueue.empty()){
        if (polystack.top() != polyqueue.front()){
            isPolyndrome = false;
            break;
        }
        polystack.pop();
        polyqueue.pop();
    }

    cout << polyndrome << " is " << (isPolyndrome ?
                                        "a polyndrome" : "not a polyndrome");
}
