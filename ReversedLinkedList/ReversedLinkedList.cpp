#include <iostream>
using namespace std;

// Definition for singly-linked list.
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(NULL) {}
};

ListNode* reverseBetween(ListNode* head, int left, int right) {
    // Edge case no change needed
    if (!head || left == right)
        return head;

    // Dummy node to for reversing at the head
    ListNode* dummy = new ListNode(0);
    dummy->next = head;

    // move to the node before the left position
    ListNode* prev = dummy;
    for (int i = 1; i < left; i++) {
        prev = prev->next;
    }

    // prev is at the node BEFORE the part to reverse
    ListNode* curr = prev->next;  // First node to reverse

    // Step 2: reverse the sublist from left to right
    ListNode* nextNode = NULL;
    ListNode* subPrev = NULL;

    for (int i = 0; i <= right - left; i++) {
        nextNode = curr->next;
        curr->next = subPrev; // Reverse pointer
        subPrev = curr;
        curr = nextNode;
    }

    // reconnect the reversed part with the rest
    prev->next->next = curr;  // Connect end of the reversed segment
    prev->next = subPrev;     // Connect beforeLeft→new head of reversed segment

    return dummy->next;
}
    //Helper function to print list
void printList(ListNode* head) {
    ListNode* temp = head;
    while (temp != nullptr) {
        cout << temp->val;
        if (temp->next != nullptr)
            cout << ", ";
        temp = temp->next;
    }
    cout << endl;
}

int main() {
    // Create nodes
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);

   
    head = reverseBetween(head, 2, 4);

    printList(head);

    return 0;
}