void deletenode(Node* prev) {
    Node* temp  = prev;
    prev->next = temp->next;
    delete temp;
}
void insertnode(Node *cur ,int data) {
    Node *temp = cur->next;
    cur->next = new Node;
    cur->next->data = data;
    cur -> next -> next   = temp;
}
