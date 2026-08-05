#ifndef BASIC_ARRAY_H
#define BASIC_ARRAY_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ==================== 结构体定义 ====================

/**
 * 基础索引结构体
 * 用于表示数组的一个连续区间
 */
typedef struct {
    int begin_index;    // 起始索引（包含）
    int end_index;      // 结束索引（包含）
} Basic_index;

// ==================== 函数声明 ====================

/**
 * 创建并初始化一个随机排列的数组
 * @param size 数组大小
 * @return 指向动态分配的数组指针，失败返回NULL
 * 
 * 功能：
 *   1. 创建一个包含0到size-1的数组
 *   2. 使用Fisher-Yates算法进行随机洗牌
 * 
 * 注意：调用者需要负责释放返回的内存
 * 示例：
 *   int *arr = createShuffledArray(10000);
 *   // ... 使用数组 ...
 *   free(arr);
 */
int* createShuffledArray(int size);

/**
 * 创建分段索引数组（2^n 分段方式）
 * @return 指向动态分配的Basic_index数组指针，失败返回NULL
 * 
 * 功能：
 *   创建一个包含12个分段的索引数组，用于对10000个元素进行分区
 *   分段大小依次递减，形成类似2^n的索引结构
 * 
 * 分段详情：
 *   段0:  0-4999    (5000个元素)
 *   段1:  5000-7499 (2500个元素)
 *   段2:  7500-8749 (1250个元素)
 *   段3:  8750-9374 (625个元素)
 *   段4:  9375-9687 (313个元素)
 *   段5:  9688-9843 (156个元素)
 *   段6:  9844-9921 (78个元素)
 *   段7:  9922-9959 (38个元素)
 *   段8:  9960-9978 (19个元素)
 *   段9:  9979-9989 (11个元素)
 *   段10: 9990-9995 (6个元素)
 *   段11: 9996-9999 (4个元素)
 * 
 * 注意：调用者需要负责释放返回的内存
 * 示例：
 *   Basic_index *idx = create_arrayIndex_2n();
 *   // ... 使用索引 ...
 *   free(idx);
 */

Basic_index* create_arrayIndex_2n(void);


int get_Index_arr(int *arr, int number);

int* updateShuffledArray(int* arr);




#endif // ARRAY_UTILS_H