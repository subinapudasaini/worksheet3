#include <iostream>
#include <list>
#include <stack>
#include <queue>
#include <algorithm>
#include <bitset>
using namespace std;
int main() {
    list<int> myList;
    for (int i = 1; i <= 5; i++) {
        myList.push_back(i);
    }

    cout << "Original list: ";
    for (list<int>::const_iterator it = myList.begin(); it != myList.end(); it++) {
        cout << *it << " ";
    }
    cout << endl;

    myList.reverse();

    cout << "Reversed list: ";
    for (list<int>::const_iterator it = myList.begin(); it != myList.end(); it++) {
        cout << *it << " ";
    }
    cout << endl;

    stack<int> binaryStack;
    int decimalNumber;
    cout << "Enter a decimal number: ";
    cin >> decimalNumber;

    while (decimalNumber > 0) {
        binaryStack.push(decimalNumber % 2);
        decimalNumber /= 2;
    }

    cout << "Binary form: ";
    while (!binaryStack.empty()) {
        cout << binaryStack.top();
        binaryStack.pop();
    }
    cout << endl;

    queue<int> myQueue;

    myQueue.push(10);
    myQueue.push(20);
    myQueue.push(30);

    cout << "Front element of queue: " << myQueue.front() << endl;
    cout << "Back element of queue: " << myQueue.back() << endl;

    myQueue.pop();

    cout << "Front element after dequeuing: " << myQueue.front() << endl;

    return 0;
}
