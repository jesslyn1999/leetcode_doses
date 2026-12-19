#include <iostream>
#include <algorithm>
#include <functional>
#include <vector>
using namespace std;


bool isPrime(int n) {
    // Numbers <= 1 are not prime
    if (n <= 1) return false;
    
    // 2 and 3 are prime
    if (n <= 3) return true;
    
    // Eliminate multiples of 2 and 3
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    // Check divisors of the form 6k ± 1 up to sqrt(n)
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    
    return true;
}

auto insertReverseSorted(std::vector<int>& vec, int value) {
    // Use std::greater<>() to search in descending order
    // (Use std::upper_bound to place duplicates after existing matches)
    auto pos = std::lower_bound(vec.begin(), vec.end(), value, std::greater<int>());
    
    auto itAdd = vec.insert(pos, value);
    return itAdd - vec.begin();
}



class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        vector<int> sortedIdx = {};
        vector<int> sortedMaxEls = {};

        for (int i=0; i<nums.size(); i++) {
            int j = 0;
            while (j < sortedIdx.size() && (!isPrime(abs(nums[i] - nums[sortedIdx[j]])))) {
                j++;
            }
            if (j >= sortedIdx.size()) {
                // no prime
                auto idxAdd = insertReverseSorted(sortedMaxEls, 1);
                sortedIdx.insert(sortedIdx.begin() + idxAdd, i);
            } else {
                auto idxAdd = insertReverseSorted(sortedMaxEls, 1 + sortedMaxEls[j]);
                sortedIdx.insert(sortedIdx.begin() + idxAdd, i);
            }
        }

        return sortedMaxEls[0];
    }
};

int main() {
    Solution solution;
    vector<int> nums{1, 3, 4, 6, 11};
    // One longest good subsequence is [1, 4, 6, 11].
    const int expected = 4;
    const int actual = solution.longestGoodSubsequence(nums);

    if (actual != expected) {
        cerr << "FAIL: expected " << expected << ", got " << actual << '\n';
        return 1;
    }

    cout << "PASS: longest good subsequence length is " << actual << '\n';
    return 0;
}
