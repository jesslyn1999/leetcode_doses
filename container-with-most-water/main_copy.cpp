#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

class Solution {
public:
    int maxArea(const std::vector<int>& heights) {
        if (heights.size() < 2) {
            return 0;
        }

        std::size_t left = 0;
        std::size_t right = heights.size() - 1;
        int bestArea = 0;

        while (left < right) {
            const int width = static_cast<int>(right - left);
            const int area = width * std::min(heights[left], heights[right]);
            bestArea = std::max(bestArea, area);

            // Keeping the shorter line while narrowing the gap cannot improve the area.
            if (heights[left] <= heights[right]) {
                ++left;
            } else {
                --right;
            }
        }

        return bestArea;
    }
};

int main() {
    Solution solution;
    const std::vector<int> heights{1, 8, 6, 2, 5, 4, 8, 3, 7};
    const int expected = 49;
    const int actual = solution.maxArea(heights);

    if (actual != expected) {
        std::cerr << "FAIL: expected " << expected << ", got " << actual << '\n';
        return 1;
    }

    std::cout << "PASS: maximum area is " << actual << '\n';
    return 0;
}
