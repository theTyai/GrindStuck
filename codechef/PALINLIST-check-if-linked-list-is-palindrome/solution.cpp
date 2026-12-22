// Node structure used:
// struct Node {
//     int val;
//     Node* next;
//     Node(int x) : val(x), next(NULL) {}
// };

bool isPalindrome(Node* head) {
    if (!head || !head->next) return true;
    Node *s=head, *f=head, *p=nullptr, *t;
    while(f && f->next) s=s->next, f=f->next->next;
    while(s) t=s->next, s->next=p, p=s, s=t;
    while(p){
        if(head->val!=p->val) return false;
        head=head->next, p=p->next;
    }
    return true;
}
