/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

class Node{
    public:
    int value;
    Node* left, *right, *parent;
    Node(int x){
        value = x;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
    }
};

class Solution {
public:

    unordered_map<Node*, int> mpp;
    unordered_map<TreeNode*, Node*> track;
    vector<int>ans;

    Node* convert(TreeNode* root, Node* parent) {
    if(root == nullptr) return nullptr;
    Node* newNode = new Node(root->val);
    track[root] = newNode;
    newNode->parent = parent;
    newNode->left = convert(root->left, newNode);
    newNode->right = convert(root->right, newNode);
    return newNode;
}

    void dfs(Node* temp, int k, int dis) {
        if(temp == nullptr || mpp.find(temp) != mpp.end())
            return;

        mpp[temp] = 1;

        if(dis == k) {
            ans.push_back(temp->value);
            return;
        }

        if(temp->left)
            dfs(temp->left, k, dis + 1);
        if(temp->right)
            dfs(temp->right, k, dis + 1);
        if(temp->parent)
            dfs(temp->parent, k, dis + 1);
    }

    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        Node *x = convert(root, NULL);
        Node *ntarget = track[target];

        dfs(ntarget, k, 0);
        return ans;
    }
};