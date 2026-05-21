/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    int pairSum(ListNode* head) {
        vector<int> d;
        ListNode* temp=head;
        while(temp) {
            d.push_back(temp->val);
            temp=temp->next;
        }
        int n=d.size(),m=INT_MIN;
        for(int i=0; i<n/2; i++) m=max(m,d[i]+d[n-i-1]);
        return m;
    }
};
