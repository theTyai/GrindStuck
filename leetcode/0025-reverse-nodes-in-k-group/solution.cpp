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
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy{0};
        dummy.next=head;
        ListNode* tail=&dummy, *curr=head;
        while(curr){
            ListNode* check=curr;
            for(int i=0; i<k; i++){
                if(!check) return dummy.next;
                check=check->next;
            }
            ListNode* temp=curr;
            for(int i=1; i<k; i++){
                ListNode* t=temp->next;
                temp->next=t->next;
                t->next=tail->next;
                tail->next=t;
            }
            tail=temp;
            curr=temp->next;
        }
        return dummy.next;
    }
};
