#ifndef RECORD_ARRAY_H
#define RECORD_ARRAY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


// ==================== 结构体定义 ====================

/**
 * 数据记录结构体
 * 用于存储一条完整的数据记录
 */
typedef struct {
    char id[20];          // 编号，如 20260522-1033
    int numbers[5];       // 5个数字
    int num;              // 额外数字字段
    char datetime[30];    // 日期时间，如 2026-05-22 17:13:00
} DataRecord;

/**
 * 动态记录数组结构体
 * 用于管理DataRecord的动态数组
 */
typedef struct {
    DataRecord *data;     // 数据指针
    int size;             // 当前元素个数
    int capacity;         // 当前容量
} RecordArray;

// ==================== 函数声明 ====================

/**
 * 创建记录数组
 * @param initial_capacity 初始容量
 * @return 指向RecordArray的指针，失败返回NULL
 * 
 * 功能：创建一个动态记录数组，初始容量为initial_capacity
 * 注意：调用者需要负责释放返回的内存
 */
RecordArray* create_record_array(int initial_capacity);

/**
 * 扩容记录数组
 * @param arr 记录数组指针
 * @return 1表示成功，0表示失败
 * 
 * 功能：将数组容量扩展为原来的2倍
 * 注意：失败时原数组保持不变
 */
int expand_record_array(RecordArray *arr);

/**
 * 添加记录到数组
 * @param arr 记录数组指针
 * @param record 要添加的记录指针
 * @return 1表示成功，0表示失败
 * 
 * 功能：向数组末尾添加一条记录，如果容量不足会自动扩容
 */
int add_record(RecordArray *arr, const DataRecord *record);

/**
 * 批量添加记录
 * @param arr 记录数组指针
 * @param records 记录数组指针
 * @param count 要添加的记录数量
 * @return 实际添加的数量
 * 
 * 功能：批量添加多条记录到数组
 */
int add_records_batch(RecordArray *arr, const DataRecord *records, int count);

/**
 * 获取指定位置的记录
 * @param arr 记录数组指针
 * @param index 索引位置
 * @return 指向DataRecord的指针，失败返回NULL
 * 
 * 功能：获取数组中指定索引的记录
 * 注意：返回的指针指向数组内部，不应被释放
 */
DataRecord* get_record(RecordArray *arr, int index);

/**
 * 删除指定位置的记录
 * @param arr 记录数组指针
 * @param index 索引位置
 * @return 1表示成功，0表示失败
 * 
 * 功能：删除数组中指定索引的记录，后面的元素向前移动
 */
int remove_record(RecordArray *arr, int index);

/**
 * 清空数组
 * @param arr 记录数组指针
 * 
 * 功能：清空所有记录，但保留已分配的内存
 */
void clear_records(RecordArray *arr);

/**
 * 打印单条记录
 * @param record 记录指针
 * 
 * 功能：以格式化方式打印一条记录
 */
void print_record(const DataRecord *record);

/**
 * 打印所有记录
 * @param arr 记录数组指针
 * @param max_count 最大打印数量（0表示全部）
 * 
 * 功能：打印数组中的所有记录（或前max_count条）
 */
void print_all_records(const RecordArray *arr, int max_count);

/**
 * 查找记录（按ID）
 * @param arr 记录数组指针
 * @param id 要查找的ID
 * @return 找到的索引，未找到返回-1
 * 
 * 功能：通过ID查找记录
 */
int find_record_by_id(const RecordArray *arr, const char *id);

/**
 * 获取数组大小
 * @param arr 记录数组指针
 * @return 当前元素个数
 */
int get_record_count(const RecordArray *arr);

/**
 * 获取数组容量
 * @param arr 记录数组指针
 * @return 当前容量
 */
int get_record_capacity(const RecordArray *arr);

/**
 * 销毁记录数组
 * @param arr 记录数组指针
 * 
 * 功能：释放所有分配的内存
 */
void destroy_record_array(RecordArray *arr);

/**
 * 创建测试记录
 * @param id ID字符串
 * @param num1-5 5个数字
 * @param num 额外数字
 * @param datetime 日期时间字符串
 * @return 填充好的DataRecord结构体
 * 
 * 功能：创建一个测试用的记录
 */
DataRecord create_test_record(const char *id, int num1, int num2, int num3, 
                              int num4, int num5, int num, const char *datetime);

#endif // RECORD_ARRAY_H