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
    ListNode* reverseEvenLengthGroups(ListNode* head) {
        int a=1;
        ListNode* t=head, * curr=head;

        while(t){
            vector<int> d;
            int cnt=0;
            while(t && cnt<a){
                d.push_back(t->val);
                t=t->next;
                cnt++;
            }
            if(d.size()%2==0) reverse(d.begin(),d.end());
            for(int j=0; j<d.size(); j++){
                curr->val=d[j];
                curr=curr->next;
            }
            a++;
        }
        return head;
    }
};
