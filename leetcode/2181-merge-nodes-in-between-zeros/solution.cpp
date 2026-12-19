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
    ListNode* mergeNodes(ListNode* head) {
        ListNode* t=head;
        ListNode* curr=head->next;

        while(curr){
            int s=0;
            while(curr->val!=0){
                s+=curr->val;
                curr=curr->next;
            }
            t->val=s;
            t->next=curr->next;
            t=t->next;
            curr=t;
        }
        return head;
    }
};
