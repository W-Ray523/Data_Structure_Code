#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//动态数组结构体
typedef struct {
    int *data;
    int size;
    int capacity;
} arraylist;

//初始化，分配初始容量
void init(arraylist *list, int initcapacity) {
    if (initcapacity <= 0) {
        initcapacity = 4;
    }
    list->data = (int*)malloc(initcapacity * sizeof(int));
    if (list->data == NULL) {
        fprintf(stderr,"初始化失败\n");
        exit(1);
    }
    list->size = 0;
    list->capacity = initcapacity;
}

//释放内存
void destroy(arraylist *list) {
    if (list->data != NULL) {
        free(list->data);
        list->data = NULL;
    }
    list->size = 0;
    list->capacity = 0;
}

//扩容
void resize(arraylist *list) {
    int newcapacity = list->capacity * 2;
    int *newdata = (int*)realloc(list->data, newcapacity * sizeof(int));
    if (newdata == NULL) {
        fprintf(stderr, "扩容失败\n");
        return;
    } 
    list->data = newdata;
    list->capacity = newcapacity;
}

//在末尾添加元素
void push_back(arraylist *list, int value) {
    if (list->size == list->capacity) {
        resize(list);
    }
    list->data[list->size] = value;
    list->size++;
}

//删除末尾元素
void pop_back(arraylist *list) {
    if (list->size == 0) {
        fprintf(stderr, "删除失败\n");
        return;
    }
    list->size--;
}

//获取指定位置的元素（需要检查越界）
int get(arraylist *list, int index) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "获取失败\n");
        exit(1);
    }
    return list->data[index];
}

//修改指定位置的元素
void set(arraylist *list, int index, int value) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "修改失败\n");
        return;
    }
    list->data[index] = value;
}

//插入指定位置的元素（后面的元素后移）
void insert(arraylist *list, int index, int value) {
    if(index < 0 || index >= list->size) {
        fprintf(stderr, "插入失败\n");
        return;
    }
    if (list->size == list->capacity) {
        resize(list);
    }
    for (int i = list->size; i > index; i--) {
        list->data[i] = list->data[i - 1];
    }
    list->data[index] = value;
    list->size++;
}

//删除指定位置的元素（后面的元素前移）
void erase(arraylist *list, int index) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "删除失败\n");
        return;
    }
    for (int i = index + 1; i < list->size - 1; i++) {
        list->data[i] = list->data[i + 1];
    }
    list->size--;
}

//查找第一个等于value的元素，返回下表，未找到返回-1
int find(arraylist *list, int value) {
    if (list->size == 0) {
        fprintf(stderr, "查找失败\n");
        return -1;
    }
    for (int i = 0; i < list->size; i++) {
        if (list->data[i] == value) {
            return i;
        }
    }
    return -1;
}

//打印所有元素
void print(arraylist *list) {
    printf("size = %d, data :", list->size);
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

//简单测试
int main() {
    arraylist list;
    init(&list, 2);     //初始容量为2

    push_back(&list, 10);
    push_back(&list, 20);
    push_back(&list, 30);   //触发扩容
    print(&list);

    insert(&list, 1, 15);
    print(&list);

    erase(&list, 2);
    print(&list);

    printf("元素20的位置:%d\n", find(&list, 20));

    set(&list, 0, 100);
    print(&list);

    pop_back(&list);
    print(&list);

    destroy(&list);
    return 0;
}