#include<iostream>
using namespace std;

// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (root == nullptr) {
            return 0;
        }
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
};

int main() {
    // Tree: [3, 9, 20, null, null, 15, 7]
    TreeNode left(9);
    TreeNode rightLeft(15);
    TreeNode rightRight(7);
    TreeNode right(20, &rightLeft, &rightRight);
    TreeNode root(3, &left, &right);

    Solution solution;
    const int expected = 3;
    const int actual = solution.maxDepth(&root);

    if (actual != expected) {
        cerr << "FAIL: expected " << expected << ", got " << actual << '\n';
        return 1;
    }

    cout << "PASS: maximum depth is " << actual << '\n';
    return 0;
}
