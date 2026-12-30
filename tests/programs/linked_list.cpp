// A list where each element points to the next one, in the memory that malloc() gives.
//
// rows: N2-15, N1-02, N1-16
// output:
//    25 16 9 4 1 0
//    0 1 4 9 16 25
//   4
//    1 4 16
//   1

extern "C" int printf(const char*, ...);
extern "C" void* malloc(unsigned long long);
extern "C" void free(void*);

struct Node {
    int value;
    Node* next;
};

Node* add_first(Node* list, int value) {
    Node* node = static_cast<Node*>(malloc(sizeof(Node)));
    node->value = value;
    node->next = list;
    return node;
}

Node* reverse(Node* list) {
    Node* result = nullptr;
    while (list != nullptr) {
        Node* next = list->next;
        list->next = result;
        result = list;
        list = next;
    }
    return result;
}

void remove(Node** list, int value) {
    for (Node** place = list; *place; place = &(*place)->next) {
        if ((*place)->value == value) {
            Node* removed = *place;
            *place = removed->next;
            free(removed);
            return;
        }
    }
}

void print(const Node* list) {
    for (; list; list = list->next) {
        printf(" %d", list->value);
    }
    printf("\n");
}

int main() {
    Node* list = nullptr;
    for (int i = 0; i < 6; ++i) {
        list = add_first(list, i * i);
    }
    print(list);
    list = reverse(list);
    print(list);
    printf("%d\n", list->next->next->value);
    remove(&list, 0);
    remove(&list, 9);
    remove(&list, 25);
    remove(&list, 1000);
    print(list);
    while (list) {
        remove(&list, list->value);
    }
    printf("%d\n", list == nullptr);
    return 0;
}
