#include <iostream>
#include <vector>
using namespace std;



class Solution {
public:
    int maxArea(vector<int>& height) {
        int minPointer = 0;
        int maxPointer = height.size();
        int maxAreaSum = 0;
        
        for (int i=0; i < height.size() - 1; i++) {
            if (maxAreaSum >= (height[i] * (height.size() - i - 1))) {
                continue;
            }
            int minValPostI = *min_element(height.begin() + i + 1, height.end());
            if (minValPostI >= height[i]) {
                int area = height[i] * (height.size() - i - 1);
                maxAreaSum = max(maxAreaSum, area);
                continue;
            }
            for (int j = height.size() - 1; j > i; j--) {
                if (maxAreaSum >= (height[i] * (j - i))) {
                    break;
                }
                int area = min(height[i], height[j]) * (j - i);
                maxAreaSum = max(maxAreaSum, area);
            }
        }
        return maxAreaSum;
    }
};



int main() {
    Solution solution;
    vector<int> heights{1, 8, 6, 2, 5, 4, 8, 3, 7};
    const int expected = 49;
    const int actual = solution.maxArea(heights);

    if (actual != expected) {
        cerr << "FAIL: expected " << expected << ", got " << actual << '\n';
        return 1;
    }

    cout << "PASS: maximum area is " << actual << '\n';
    return 0;
}
