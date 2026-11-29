class Solution {
    TreeNode* curr;

    void inorder(TreeNode* node) {
        if (!node) return;
        inorder(node->left);
        node->left = nullptr;
        curr->right = node;
        curr = node;
        inorder(node->right);
    }

public:
    TreeNode* increasingBST(TreeNode* root) {
        TreeNode dummy(0);
        curr = &dummy;
        inorder(root);
        return dummy.right;
    }
};