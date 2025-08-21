#include <iostream>
using namespace std;

void test(int i) {
    if(i >= 5) return;
    i++;
    test(i);
    cout << "hello";
}

int main() {
    test(0);  // 调用test函数
    return 0;
}