#include<stdio.h>
#include<stdlib.h>

//节点结构体
typedef struct Node {
    int data;
    struct Node *next;      //指向下一个节点
} Node;

//链表结构体（包含头指针和链表长度）
typedef struct {
    Node *head;     //头指针
    int size;       //节点个数
} Linkedlist;

//初始化链表
void init(Linkedlist *list) {
    list->head = NULL;
    list->size = 0;
}

//创建新节点（封装malloc）
Node* createNode(int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "内存分配失败\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

//头插法
void push_front(Linkedlist *list, int value) {
   Node *newNode = createNode(value);
   newNode->next = list->head;
   list->head = newNode;
   list->size++;
}

//尾插法
void push_back(Linkedlist *list, int value) {
    Node *newNode = createNode(value);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node *cur = list->head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = newNode;
    }
    list->size++;
}

//头删法
void pop_front(Linkedlist *list) {
    if (list->head == NULL) {
        fprintf(stderr, "链表为空，无法删除\n");
        return;
    }
    Node *temp = list->head;
    list->head = list->head->next;
    free(temp);
    list->size--;
}

//尾删法
void pop_back(Linkedlist *list) {
    if (list->head == NULL) {
        fprintf(stderr, "链表为空，无法删除\n");
        return;
    }
    //只有一个节点的情况
    if (list->head->next == NULL) {
        free(list->head);
        list->head = NULL;
    } else {
        Node *cur = list->head;
        //找到倒数第二个节点
        while (cur->next->next != NULL) {
            cur = cur->next;
        }
        free(cur->next);
        cur->next = NULL;
    }
    list->size--;
}

//按位置插入（0为头位置）
void insert(Linkedlist *list, int index, int value) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "插入位置无效\n");
        return;
    }
    if (index == 0) {
        push_front(list, value);
        return;
    }
    Node *newNode = createNode(value);
    Node *cur = list->head;
    //找到插入位置的前一个节点
    for (int i = 0; i < index - 1; i++) {
        cur = cur->next;
    }
    newNode->next = cur->next;
    cur->next = newNode;
    list->size++;
}

//按位置删除
void erase(Linkedlist *list, int index) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "删除位置无效\n");
        return;
    }
    if (index == 0) {
        pop_front(list);
        return; 
    }
    Node *cur = list->head;
    for (int i = 0; i < index - 1; i++) {
        cur = cur->next;
    }
    Node *temp = cur->next;
    cur->next = temp->next;
    free(temp);
    list->size--;
}

//查找第一个等于value的节点，返回节点指针（若未找到则返回NULL）
Node* find(Linkedlist *list, int value) {
    Node *cur = list->head;
    while (cur != NULL) {
        if (cur->data == value) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

//打印所有节点
void print(Linkedlist *list) {
    Node *cur = list->head;
    printf("size=%d, data:", list->size);
    while (cur != NULL) {
        printf("%d ", cur->data);
        cur = cur->next;
    }
    printf("\n");
}

//释放整个链表
void destroy(Linkedlist *list) {
    Node *cur = list->head;
    while (cur != NULL) {
        Node *temp = cur;
        cur = cur->next;
        free(temp);
    }
    list->head = NULL;
    list->size = 0;
}

//反转链表
void reverse(Linkedlist *list) {
    Node *prev = NULL;
    Node *cur = list->head;
    Node *next = NULL;
    while (cur != NULL) {
        next = cur->next;       //保存下一个节点
        cur->next = prev;       //反转指针
        prev = cur;             //移动prev
        cur = next;             //移动cur
    }
    list->head = prev;          //新头节点
}

//简单测试
int main() {
    Linkedlist list;
    init(&list);

    push_front(&list, 10);
    push_front(&list, 20);
    push_back(&list, 30);
    print(&list);       //期望：20 10 30

    insert(&list, 1, 15);
    print(&list);       //20 15 10 30

    erase(&list, 2);
    print(&list);       //20 15 30

    Node *found = find(&list, 15);
    if (found) printf("找到15\n");

    reverse(&list);
    print(&list);       //30 15 20

    destroy(&list);
    return 0;
}