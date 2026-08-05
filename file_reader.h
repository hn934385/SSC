#ifndef FILE_READER_H
#define FILE_READER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "record_array.h"

// ==================== 宏定义 ====================
#define MAX_LINE 1024      // 每行最大长度
#define MAX_FIELDS 10      // 最大字段数
#define INITIAL_CAPACITY 1000  // 初始容量

// ==================== 函数声明 ====================


/**
 * 打印所有记录（限制数量）
 * @param arr 记录数组指针
 * @param max_count 最大打印数量（0表示全部）
 * 
 * 功能：打印数组中的记录，可限制打印数量
 */
void print_all_records(const RecordArray *arr, int max_count);

/**
 * 从文件读取数据
 * @param filename 文件名
 * @return 指向RecordArray的指针，失败返回NULL
 * 
 * 功能：从文本文件读取数据并创建记录数组
 * 
 * 文件格式要求：
 *   每行格式：编号\t数字1,数字2,数字3,数字4,数字5\t日期时间
 *   示例：20260522-1033\t1,2,3,4,5\t2026-05-22 17:13:00
 * 
 * 注意：
 *   1. 字段之间用制表符(\t)分隔
 *   2. 数字之间用逗号(,)分隔
 *   3. 日期时间格式：YYYY-MM-DD HH:MM:SS
 *   4. 调用者需要负责释放返回的内存
 */
RecordArray* readFileData();

/**
 * 从文件读取数据（使用默认文件名 data.txt）
 * @return 指向RecordArray的指针，失败返回NULL
 * 
 * 功能：从默认文件 data.txt 读取数据
 * 注意：调用者需要负责释放返回的内存
 */
RecordArray* read_file_data_default(void);

/**
 * 解析一行数据
 * @param line 要解析的行
 * @param record 存储解析结果的记录指针
 * @return 1表示成功，0表示失败
 * 
 * 功能：解析一行文本，提取编号、数字和日期时间
 */
int parse_line(const char *line, DataRecord *record);

/**
 * 解析数字字符串（逗号分隔）
 * @param num_str 数字字符串（如 "1,2,3,4,5"）
 * @param numbers 存储解析结果的数组（5个元素）
 * @param num 存储计算后的num值
 * @return 1表示成功，0表示失败
 * 
 * 功能：解析逗号分隔的数字，并计算num值
 */
int parse_numbers(const char *num_str, int numbers[5], int *num);

/**
 * 计算num值（根据5个数字的权重）
 * @param numbers 包含5个数字的数组
 * @return 计算后的num值
 * 
 * 功能：根据特定权重计算num值
 * 算法：num = numbers[1]*1000 + numbers[2]*100 + numbers[3]*10 + numbers[4]
 */
int calculate_num(const int numbers[5]);

/**
 * 显示文件读取统计信息
 * @param filename 文件名
 * @param count 读取的记录数
 * 
 * 功能：打印文件读取的统计信息
 */
void show_read_stats(const char *filename, int count);

/**
 * 释放记录数组
 * @param arr 记录数组指针
 * 
 * 功能：释放记录数组及其所有数据
 * 注意：与 destroy_record_array 功能相同，为了兼容性保留
 */
void free_record_array(RecordArray *arr);

#endif // FILE_READER_H