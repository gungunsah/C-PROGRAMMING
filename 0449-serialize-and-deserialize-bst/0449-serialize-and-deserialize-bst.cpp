class Codec {
public:

    string serialize(TreeNode* root) {
        if (!root) return "";
        string s;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();

            if (curr == NULL) {
                s += "#,";
            } else {
                s += to_string(curr->val) + ",";
                q.push(curr->left);
                q.push(curr->right);
            }
        }
        return s;
    }

    TreeNode* deserialize(string data) {
        if (data.empty()) return NULL;

        stringstream ss(data);
        string token;

        getline(ss, token, ',');
        TreeNode* root = new TreeNode(stoi(token));

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();

            // left child
            if (!getline(ss, token, ',')) break;
            if (token != "#") {
                curr->left = new TreeNode(stoi(token));
                q.push(curr->left);
            }

            // right child
            if (!getline(ss, token, ',')) break;
            if (token != "#") {
                curr->right = new TreeNode(stoi(token));
                q.push(curr->right);
            }
        }
        return root;
    }
};