#include <iostream>
#include <vector>
using namespace std;


class Solution {
public:
    bool canJump(vector<int>& nums) {
        int maxReach = 0;
        int i = 0;
        while ((i<nums.size()) && (maxReach >= i)) {
            int reachIdx = i + nums[i];
            maxReach = max(maxReach, reachIdx);
            if (reachIdx >= nums.size() - 1) {
                return true;
            }
            i++;
        }
        if (maxReach < i ) {
            return false;
        }
        return true;
    }
};


int main() {
    Solution solution;
    vector<int> nums{2, 3, 1, 1, 4};
    const bool expected = true;
    const bool actual = solution.canJump(nums);

    cout << boolalpha;
    cerr << boolalpha;
    if (actual != expected) {
        cerr << "FAIL: expected " << expected << ", got " << actual << '\n';
        return 1;
    }

    cout << "PASS: can jump to the last index = " << actual << '\n';
    return 0;
}
