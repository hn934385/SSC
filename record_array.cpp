#include "record_array.h"



// 创建记录数组
RecordArray* create_record_array(int initial_capacity) {
    RecordArray *arr = (RecordArray*)malloc(sizeof(RecordArray));
    if (arr == NULL) return NULL;
    
    arr->data = (DataRecord*)malloc(initial_capacity * sizeof(DataRecord));
    if (arr->data == NULL) {
        free(arr);
        return NULL;
    }
    
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}

// 扩容函数
int expand_record_array(RecordArray *arr) {
    if (arr == NULL) return 0;
    
    int new_capacity = arr->capacity * 2;
    DataRecord *new_data = (DataRecord*)realloc(arr->data, new_capacity * sizeof(DataRecord));
    
    if (new_data == NULL) return 0;
    
    arr->data = new_data;
    arr->capacity = new_capacity;
    return 1;
}

// 添加记录
int add_record(RecordArray *arr, const DataRecord *record) {
    if (arr == NULL || record == NULL) return 0;
    
    if (arr->size >= arr->capacity) {
        if (!expand_record_array(arr)) {
            return 0;
        }
        printf("数组扩容: 容量 %d -> %d\n", arr->capacity/2, arr->capacity);
    }
    
    arr->data[arr->size] = *record;
    arr->size++;
    return 1;
}
/**
 * 获取指定位置的记录
 */
DataRecord* get_record(RecordArray *arr, int index) {
    if (!arr || index < 0 || index >= arr->size) {
        return NULL;
    }

    return &arr->data[index];
}

/**
 * 删除指定位置的记录
 */
int remove_record(RecordArray *arr, int index) {
    if (!arr || index < 0 || index >= arr->size) {
        return 0;
    }

    // 将后面的元素向前移动
    for (int i = index; i < arr->size - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }

    arr->size--;
    return 1;
}

/**
 * 获取数组大小
 */
int get_record_count(const RecordArray *arr) {
    if (!arr) {
        return 0;
    }
    return arr->size;
}

// 销毁数组
void destroy_record_array(RecordArray *arr) {
    if (arr != NULL) {
        free(arr->data);
        free(arr);
    }
}
 
