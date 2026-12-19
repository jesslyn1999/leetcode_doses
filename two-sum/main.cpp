// https://leetcode.com/problems/two-sum/

#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        for (int i=0; i< nums.size(); i++) {
            int targetEl = target - nums[i];
            auto it = find(nums.begin() + i + 1, nums.end(), targetEl);
            if (it != nums.end()) {
                return {i, static_cast<int>(distance(nums.begin(), it))};
            }
        }
        return {};
    }
};

int main(int argc, char* argv[]) {
    // Your code here
    Solution sol;
    vector<int> nums{3, 2, 4};
    vector<int> res = sol.twoSum(nums, 6);

    for (int i = 0; i < res.size(); i++) {
        cout << res[i] << " ";
    }
    return 0;
}