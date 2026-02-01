#include <iostream>
#include <atomic>
#include <random>
using namespace std;

const int SIZE = 20;
int arr[SIZE];
atomic<int> counter{ 0 };
void initArray() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(-20, 20);

    for (int i = 0; i < SIZE; i++) {
        arr[i] = dist(gen);
    }
}
void printArray() {
    for (int i = 0; i < SIZE; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}
int countEven() {
    counter = 0; 

    for (int i = 0; i < SIZE; i++) {
        if (arr[i] % 2 == 0) {
            counter.fetch_add(1);
        }
    }
    return counter.load();
}
int countNegative() {
    counter = 0;

    for (int i = 0; i < SIZE; i++) {
        if (arr[i] < 0) {
            counter.fetch_add(1);
        }
    }
    return counter.load();
}
int main() {
    initArray();
    cout << "Массив:\n";
    printArray();

    cout << "Количество чётных элементов: " << countEven() << endl;
    cout << "Количество отрицательных элементов: " << countNegative() << endl;

    return 0;
}
