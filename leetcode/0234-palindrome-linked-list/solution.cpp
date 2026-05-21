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
    bool isPalindrome(ListNode* head) {
        vector<int> d;
        while(head) d.push_back(head->val), head=head->next;
        for(int i=0; i<d.size()/2; i++) if(d[i]!=d[d.size()-1-i]) return false;
        return true;
    }
};
