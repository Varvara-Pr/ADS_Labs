#include "LinkedList.h"
#include <iostream>

using namespace std;


int main() {

    size_t len = 1;
    cout << "Input length: ";
    cin >> len;
    int start = 0, end = 0;
    unsigned int seed = 0;
    cout << "Input start rand: ";
    cin >> start;
    cout << "Input end rand: ";
    cin >> end;
    cout << "Input seed (0 for random): ";
    cin >> seed;

    LinkedList<int> list(len, start, end, seed);

    cout << "Original list: " << list << "\n";

    reverse(list);
    cout << "After reverse_list: " << list << "\n";

    size_t index;
    cout << "Enter index to read: ";
    cin >> index;
    if (index < list.size()) {
        cout << "list[" << index << "] = " << list[index] << "\n";
    }
    else {
        cout << "Index out of range!\n";
    }

    cout << "Enter index to modify: ";
    cin >> index;
    if (index < list.size()) {
        int new_value;
        cout << "Enter new value for list[" << index << "]: ";
        cin >> new_value;
        list[index] = new_value;
        cout << "After modification: " << list << "\n";
    }
    else {
        cout << "Index out of range!\n";
    }
    cout << "\n";

    int value;
    cout << "Enter value to push to head: ";
    cin >> value;
    list.push_head(value);
    cout << "After push_head(" << value << "): " << list << "\n";

    cout << "Enter value to push to tail: ";
    cin >> value;
    list.push_tail(value);
    cout << "After push_tail(" << value << "): " << list << "\n\n";

    list.pop_head();
    cout << "After pop_head: " << list << "\n";

    list.pop_tail();
    cout << "After pop_tail: " << list << "\n\n";

    cout << "Enter value to delete: ";
    cin >> value;
    list.delete_node(value);
    cout << "After delete_node(" << value << "): " << list << "\n\n";

    cout << "Create another list to add:\n";
    cout << "Enter length: ";
    cin >> len;
    LinkedList<int> list2(len, start, end, seed + 1);
    cout << "Second list: " << list2 << "\n";

    list.push_head(list2);
    cout << "After push_head(second_list): " << list << "\n";

    list.push_tail(list2);
    cout << "After push_tail(second_list): " << list << "\n";

    cout << "\nTest completed successfully!\n";
    return 0;

}