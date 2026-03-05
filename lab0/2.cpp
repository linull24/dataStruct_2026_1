#include <iostream>
using namespace std;

struct node {
    int id;
    node* prev;
    node* next;
};

node* buildCircle(int n) {
    node* head = 0;
    node* tail = 0;
    for (int i = 1; i <= n; i++) {
        node* cur = new node;
        cur->id = i;
        if (head == 0) {
            head = cur;
            tail = cur;
            cur->next = cur;
            cur->prev = cur;
        } else {
            cur->prev = tail;
            cur->next = head;
            tail->next = cur;
            head->prev = cur;
            tail = cur;
        }
    }
    return head;
}

node* stepNode(node* start, int step, bool goNext) {
    node* cur = start;
    for (int i = 1; i < step; i++) {
        if (goNext) {
            cur = cur->next;
        } else {
            cur = cur->prev;
        }
    }
    return cur;
}

bool isRemoved(node* p, node* a, node* b, bool samePick) {
    if (samePick) {
        return p == a;
    }
    return p == a || p == b;
}

void removeOne(node*& head, node* target, int& leftCount) {
    if (leftCount == 1) {
        delete target;
        head = 0;
        leftCount = 0;
        return;
    }
    target->prev->next = target->next;
    target->next->prev = target->prev;
    if (head == target) {
        head = target->next;
    }
    delete target;
    leftCount--;
}

node* insertBefore(node*& head, node* pos, int newId, int& leftCount) {
    node* cur = new node;
    cur->id = newId;

    if (head == 0) {
        cur->next = cur;
        cur->prev = cur;
        head = cur;
        leftCount = 1;
        return cur;
    }

    cur->prev = pos->prev;
    cur->next = pos;
    pos->prev->next = cur;
    pos->prev = cur;

    if (head == pos) {
        head = cur;
    }

    leftCount++;
    return cur;
}

int main() {
    int n, k, m;
    cin >> n >> k >> m;

    node* head = buildCircle(n);
    int leftCount = n;
    int nextId = n + 1;

    node* xCurrent = head;
    node* yCurrent = head->prev;

    bool firstRound = true;

    while (leftCount > 0) {
        node* xPick = stepNode(xCurrent, k, true);
        node* yPick = stepNode(yCurrent, m, false);

        if (!firstRound) {
            cout << "; ";
        }
        firstRound = false;

        if (xPick == yPick) {
            cout << xPick->id;

            if (leftCount == 1) {
                removeOne(head, xPick, leftCount);
                break;
            }

            node* xNext = xPick->next;
            node* yNext = xPick->prev;
            removeOne(head, xPick, leftCount);
            xCurrent = xNext;
            yCurrent = yNext;
        } else {
            cout << xPick->id << ", " << yPick->id;

            if (leftCount == 2) {
                removeOne(head, xPick, leftCount);
                removeOne(head, yPick, leftCount);
                continue;
            }

            node* xNext = xPick->next;
            while (isRemoved(xNext, xPick, yPick, false)) {
                xNext = xNext->next;
            }

            node* yNext = yPick->prev;
            while (isRemoved(yNext, xPick, yPick, false)) {
                yNext = yNext->prev;
            }

            removeOne(head, xPick, leftCount);
            removeOne(head, yPick, leftCount);

            if (leftCount > 0) {
                xCurrent = xNext;
                yCurrent = yNext;
                xCurrent = insertBefore(head, xCurrent, nextId, leftCount);
                nextId++;
            }
        }
    }

    cout << '\n';
    return 0;
}
