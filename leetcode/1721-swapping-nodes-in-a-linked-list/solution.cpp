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
    ListNode* swapNodes(ListNode* head, int k) {
        int n=0;
        ListNode* t=head;
        while(t) n++, t=t->next;
        int n1, n2;
        t=head;
        for(int i=0; i<n; i++){
            if(i==k-1) n1=t->val;
            if(i==n-k) n2=t->val;
            t=t->next;
        }
        swap(n1,n2);
        t=head;
        for(int i=0; i<n; i++){
            if(i==k-1) t->val=n1;
            if(i==n-k) t->val=n2;
            t=t->next;
        }
        return head;
    }
};
