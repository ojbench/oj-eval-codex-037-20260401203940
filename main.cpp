#include <bits/stdc++.h>
using namespace std;

namespace DoubleLinkList {
struct NODE {
    int data{};
    NODE *next{nullptr};
    NODE *pre{nullptr};
    NODE() = default;
    explicit NODE(int val) : data(val), next(nullptr), pre(nullptr) {}
};

static NODE *head = nullptr, *tail = nullptr;
static int len = 0;

void Pre() {
    head = new NODE();
    tail = new NODE();
    head->pre = nullptr;
    tail->next = nullptr;
    head->next = tail;
    tail->pre = head;
    len = 0;
}

static NODE *move(int i) {
    NODE *cur = head;
    for (int j = 0; j <= i; j++) cur = cur->next; // from head sentinel
    return cur; // points to element at index i
}

void insert(int i, int x) {
    NODE *pos;
    if (i == len) {
        pos = tail; // insert before tail
    } else {
        pos = move(i); // existing node at index i
    }
    NODE *node = new NODE(x);
    NODE *prev = pos->pre;
    node->next = pos;
    node->pre = prev;
    prev->next = node;
    pos->pre = node;
    ++len;
}

void remove(int i) {
    NODE *target = move(i);
    NODE *prev = target->pre;
    NODE *nxt = target->next;
    prev->next = nxt;
    nxt->pre = prev;
    delete target;
    --len;
}

int Get_length() { return len; }

int Query(int i) {
    if (i < 0 || i >= len) return -1;
    return move(i)->data;
}

void Print() {
    if (len == 0) {
        cout << -1 << '\n';
        return;
    }
    NODE *cur = head->next;
    for (int idx = 0; idx < len; ++idx) {
        if (idx) cout << ' ';
        cout << cur->data;
        cur = cur->next;
    }
    cout << '\n';
}

void Clear() {
    if (!head) return;
    NODE *cur = head->next;
    while (cur != tail) {
        NODE *nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    delete head;
    delete tail;
    head = tail = nullptr;
    len = 0;
}

} // namespace DoubleLinkList

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    int op, x, p;
    int ans;
    DoubleLinkList::Pre();
    for (int _ = 0; _ < n; ++_) {
        cin >> op;
        switch (op) {
            case 0:
                ans = DoubleLinkList::Get_length();
                cout << ans << '\n';
                break;
            case 1:
                cin >> p >> x;
                DoubleLinkList::insert(p, x);
                break;
            case 2:
                cin >> p;
                ans = DoubleLinkList::Query(p);
                cout << ans << '\n';
                break;
            case 3:
                cin >> p;
                DoubleLinkList::remove(p);
                break;
            case 4:
                DoubleLinkList::Print();
                break;
        }
    }
    DoubleLinkList::Clear();
    return 0;
}
