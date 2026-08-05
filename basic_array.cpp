#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "basic_array.h"

// 创建并初始化数组
int* createShuffledArray(int size) {
    // 分配内存
    int *arr = (int*)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("内存分配失败\n");
        return NULL;
    }
    

    // 初始化为0到size-1
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }
    
    // 随机排列
    srand((unsigned int)time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
       // printf("%d", arr[i]);
    }
    
    return arr;
}

int* updateShuffledArray(int* arr){
    int size = 10000;

    srand((unsigned int)time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
        // printf("%d", arr[i]);
    }

    return arr;
}

int get_Index_arr(int *arr, int number) {
    if (arr == NULL) {
        return -1;
    }

    // 线性查找（适用于小数组或未排序数组）
    for (int i = 0; i < 10000; i++) {  // 假设数组大小为10000
        if (arr[i] == number) {
            return i;
        }
    }
    return -1;  // 未找到
}

Basic_index*  create_arrayIndex_2n(){
   
    Basic_index *arr = (Basic_index*)malloc(12 * sizeof(Basic_index));
    if (arr == NULL) {
        printf("内存分配失败\n");
        return NULL;
    }
    arr[0].begin_index=0;
    arr[0].end_index=4999;
    arr[1].begin_index=5000;
    arr[1].end_index=7499;
    arr[2].begin_index=7500;
    arr[2].end_index=8749;
    arr[3].begin_index=8750;
    arr[3].end_index=9374;
    arr[4].begin_index=9375;
    arr[4].end_index=9687;
    arr[5].begin_index=9688;
    arr[5].end_index=9843;
    arr[6].begin_index=9844;
    arr[6].end_index=9921;
    arr[7].begin_index=9922;
    arr[7].end_index=9960;
    arr[8].begin_index=9961;
    arr[8].end_index=9980;
    arr[9].begin_index=9981;
    arr[9].end_index=9990;
    arr[10].begin_index=9991;
    arr[10].end_index=9995;
    arr[11].begin_index=9996;
    arr[11].end_index=9999;

    return  arr;

}


