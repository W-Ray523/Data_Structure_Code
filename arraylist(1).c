//动态数组结构体
//初始化，分配初始容量
//释放内存
//扩容
//在末尾添加元素
//删除末尾元素
//获取指定位置的元素（需要检查越界）
//修改指定位置的元素
//插入指定位置的元素（后面的元素后移）
//删除指定位置的元素（后面的元素前移）
//查找第一个等于value的元素，返回下表，未找到返回-1
//打印所有元素
//简单测试

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//动态数组结构体
typedef struct {
    int *data;      //当前数组首地址
    int size;       //当前容量
    int capacity;   //总容量
} Arraylist;

//初始化，分配初始容量
void init(Arraylist *list, int initcapacity) {
    if (initcapacity <= 0) {
        initcapacity = 4;
    }
    list->data = (int*)malloc(initcapacity * sizeof(int));
    if (list->data == NULL) {
        fprintf(stderr, "分配初始容量失败\n");
        exit(1);
    }
    list->size = 0;
    list->capacity = initcapacity;
}

//释放内存
void destroy(Arraylist *list) {
    if (list->data != NULL) {
        free(list->data);
        list->data = NULL;
    }
    list->size = 0;
    list->capacity = 0;
}

//扩容
void resize(Arraylist *list) {
    int newcapacity = list->capacity * 2;
    int *newdata = (int*)realloc(list->data, newcapacity * sizeof(int));
    if (list->data == NULL) {
        fprintf(stderr, "扩容失败\n");
        return;
    }
    list->data = newdata;
    list->capacity = newcapacity;
}

//在末尾添加元素
void push_back(Arraylist *list, int value) {
    if (list->size == list->capacity) {
        resize(list);
    }
    list->data[list->size] = value;
    list->size++;
}

//删除末尾元素
void pop_back(Arraylist *list) {
    if (list->size == NULL) {
        fprintf(stderr, "删除失败\n");
    }
    list->size--;
}

//获取指定位置的元素（需要检查越界）
int get(Arraylist *list, int index) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "获取失败\n");
        exit(1);
    }
    return list->data[index];
}

//修改指定位置的元素（后面的元素后移）
void set(Arraylist *list, int index, int value) {
    if (index < 0 ||index >= list->size) {
        fprintf(stderr, "修改失败\n");
        return;
    }
    list->data[index] = value;
}

//插入指定位置的元素（后面的元素后移）
void insert(Arraylist *list,int index, int value) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "插入失败\n");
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
void erase(Arraylist *list, int index) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "删除失败\n");
        return;
    }
    for (int i = index; i < list->size; i++) {
        list->data[i] = list->data[i + 1];
    }
    list->size--;
}

//查找第一个等于value的元素，返回下表，未找到返回-1
int find(Arraylist *list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->data[i] == value) {
            return i;
        }
    }
    return -1;
}

//打印所有元素
void print(Arraylist *list) {
    printf("size = %d, capacity = %d, data: ", list->size, list->capacity);
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

//简单测试
int main() {
    Arraylist list;

    init(&list, 2);

    push_back(&list, 10);
    push_back(&list, 20);
    push_back(&list, 30);
    print(&list);

    insert(&list, 1, 15);
    print(&list);

    erase(&list, 2);
    print(&list);

    set(&list, 0, 100);
    print(&list);

    pop_back(&list);
    print(&list);

    destroy(&list);
    return 0;
}