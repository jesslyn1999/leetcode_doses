
#include <iostream>
using namespace std;


// Definition for singly-linked list.
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};


class Solution {
private:
    int excDigit = 0;

public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        if (l1 == nullptr && l2 == nullptr) {
            if (excDigit>0) {
                return new ListNode(excDigit);
            } else {
                return nullptr;
            }
        }

        int sum = (l1 ? l1->val : 0) + (l2 ? l2->val : 0) + excDigit;
        excDigit = 0;

        if (sum >= 10) {
            excDigit = 1;
            sum -= 10;
        }

        return new ListNode(sum, addTwoNumbers(
            l1? l1->next : l1,
            l2? l2->next : l2
        ));
    }
};

int main() {
    // 342 is stored as 2 -> 4 -> 3.
    ListNode firstLast(3);
    ListNode firstMiddle(4, &firstLast);
    ListNode first(2, &firstMiddle);

    // 465 is stored as 5 -> 6 -> 4.
    ListNode secondLast(4);
    ListNode secondMiddle(6, &secondLast);
    ListNode second(5, &secondMiddle);

    Solution sol;
    ListNode* current = sol.addTwoNumbers(&first, &second);

    const int digitCount = 3;
    const int expected[digitCount] = {7, 0, 8};

    cout << "Actual: ";
    const ListNode* node = current;
    for (int i = 0; i < digitCount && node != nullptr; ++i) {
        cout << node->val;
        node = node->next;
        if (node != nullptr) {
            cout << " -> ";
        }
    }
    if (current == nullptr) {
        cout << "(empty)";
    } else if (node != nullptr) {
        cout << "...";
    }
    cout << '\n';

    for (int digit : expected) {
        if (current == nullptr) {
            cerr << "FAIL: result ended before digit " << digit << '\n';
            return 1;
        }
        if (current->val != digit) {
            cerr << "FAIL: expected " << digit << ", got " << current->val << '\n';
            return 1;
        }
        current = current->next;
    }

    if (current != nullptr) {
        cerr << "FAIL: result has extra nodes\n";
        return 1;
    }

    cout << "PASS: 342 + 465 gives 7 -> 0 -> 8\n";
    return 0;
}
