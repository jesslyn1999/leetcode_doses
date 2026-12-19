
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
    ListNode* addDigits(ListNode* l1, ListNode* l2, int carry) {
        if (l1 == nullptr && l2 == nullptr && carry == 0) {
            return nullptr;
        }

        int firstDigit = l1 ? l1->val : 0;
        int secondDigit = l2 ? l2->val : 0;
        int sum = firstDigit + secondDigit + carry;

        ListNode* nextL1 = l1 ? l1->next : nullptr;
        ListNode* nextL2 = l2 ? l2->next : nullptr;
        ListNode* remainingDigits = addDigits(nextL1, nextL2, sum / 10);
        return new ListNode(sum % 10, remainingDigits);
    }

public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        return addDigits(l1, l2, 0);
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

    const int expected[] = {7, 0, 8};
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
