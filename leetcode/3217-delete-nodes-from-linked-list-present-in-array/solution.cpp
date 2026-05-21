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
    ListNode* modifiedList(vector<int>& nums, ListNode* head) {
        if(nums.size() == 0 || head == NULL) return head;
        unordered_set<int> s(nums.begin(), nums.end());
        while(s.count(head->val)) head=head->next;
        if(head==NULL) return NULL;
        ListNode* temp=head;
        while(temp->next)
        {
            if(s.count(temp->next->val)) temp->next=temp->next->next;
            else temp=temp->next;
        }
        return head;
    }
};
