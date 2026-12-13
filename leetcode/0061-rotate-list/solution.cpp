class Solution {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if(!head||!head->next||k==0) return head;
        int n=0;
        ListNode* h=head;
        while(h) n++, h=h->next;
        k%=n;
        if(k==0) return head;
        h=head;
        for(int i=1; i<n-k; i++) h=h->next;
        ListNode* t=h->next;
        h->next=nullptr;
        ListNode* temp=t;
        while (temp->next) temp=temp->next;
        temp->next=head;
        return t;
    }
};
