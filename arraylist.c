#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//动态数组结构体
typedef struct {
    int *data;      //指向动态分配的数组首地址
    int size;       //当前存储的元素个数
    int capacity;   //当前分配的总容量
} Arraylist;

//初始化：分配初始容量，设置size=0
void init(Arraylist *list, int initialCapacity) {
    if (initialCapacity <= 0) {
        initialCapacity = 4;    //默认容量
    }
    list->data = (int*)malloc(initialCapacity * sizeof(int));
    if (list->data == NULL) {
        fprintf(stderr, "内存分配失败\n");
        exit(1);    //立即终止整个程序
    }
    list->size = 0;
    list->capacity = initialCapacity;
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

//扩容：按原容量的2倍扩大
void resize(Arraylist *list) {
    int newCapacity = list->capacity * 2;
    int *newData = (int*)realloc(list->data, newCapacity * sizeof(int));
    if (newData == NULL) {
        fprintf(stderr, "扩容失败\n");
        return;
    }
    list->data = newData;
    list->capacity = newCapacity;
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
    if (list->size == 0) {
        fprintf(stderr, "数组为空，无法删除\n");
        return;
    }
    list->size--;
}

//获取指定位置的元素（需要检查越界）
int get(Arraylist *list, int index) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "索引越界\n");
        exit(1);
    }
    return list->data[index];
}


//修改指定位置的元素
void set(Arraylist *list, int index, int value) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "索引越界\n");
        return;
    }
    list->data[index] = value;
}

//插入指定位置的元素（后面的元素后移）
void insert(Arraylist *list, int index, int value) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "插入位置无效\n");
        return;
    }
    if (list->size == list->capacity) {
        resize(list);
    }
    //后移元素：从最后一个元素开始到index位置，依次后移一位
    for (int i = list->size; i > index; i--) {
        list->data[i] = list->data[i - 1];
    }
    list->data[index] = value;
    list->size++;
}

//删除指定位置的元素（后面的元素前移）
void erase(Arraylist *list, int index) {
    if (index < 0 || index >= list->size) {
        fprintf(stderr, "删除位置无效\n");
        return;
    }
    //前移元素：从index+1开始到末尾，依次前移一位
    for (int i = index + 1; i < list->size - 1; i++) {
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