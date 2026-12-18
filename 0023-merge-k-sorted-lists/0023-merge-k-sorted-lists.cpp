class Solution {
public:
    struct Node {
        int value;
        int arrIndex;
        int elemIndex;

        bool operator>(const Node& other) const {
            return value > other.value;
        }
    };

    // Array version (aapka original logic, errors fix karke)
    vector<int> mergeKSortedArrays(vector<vector<int>>& arrays) {
        priority_queue<Node, vector<Node>, greater<Node>> minHeap;
        vector<int> result;

        for (int i = 0; i < (int)arrays.size(); i++) {
            if (!arrays[i].empty()) {
                minHeap.push({arrays[i][0], i, 0});
            }
        }
        while (!minHeap.empty()) {
            Node top = minHeap.top();
            minHeap.pop();
            result.push_back(top.value);
            int nextIndex = top.elemIndex + 1;
            if (nextIndex < (int)arrays[top.arrIndex].size()) {
                minHeap.push({arrays[top.arrIndex][nextIndex], top.arrIndex, nextIndex});
            }
        }
        return result;
    }

    // LeetCode 23 ka asli solution (linked lists)
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> minHeap(cmp);

        for (ListNode* l : lists) {
            if (l) minHeap.push(l);
        }

        ListNode dummy;
        ListNode* tail = &dummy;

        while (!minHeap.empty()) {
            ListNode* node = minHeap.top();
            minHeap.pop();
            tail->next = node;
            tail = node;
            if (node->next) minHeap.push(node->next);
        }
        return dummy.next;
    }
};