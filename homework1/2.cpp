#include<iostream>
using namespace std;
/*
1->2 > 3->4
1<-2 3->4
*/
struct Node {
    int data;
    Node* next;
};

void insert(Node*& head, int x) {
    Node* p = new Node;
    p->data = x;
    p->next = head;
    head = p;
}

void print(Node* head) {
    Node* p = head;
    while (p != NULL) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

Node* reverse(Node* head) {
    Node* p = nullptr;
    Node* cur = head;
    Node* next = nullptr;
    while (cur != nullptr) {
        next = cur->next;
        cur->next = p;
        p = cur;
        cur = next;
    }
    return p;
}

int main() {
    Node* head = NULL;

    insert(head, 4);
    insert(head, 3);
    insert(head, 2);
    insert(head, 1);
    print(head);
    head = reverse(head);
    print(head);
    return 0;
}