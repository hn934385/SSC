#ifndef KLINE_CORE_H
#define KLINE_CORE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "record_array.h"

// K线数据结构
typedef struct {
    double open;
    double high;
    double low;
    double close;
    double volume;
    double value;
    int64_t time;
} KLineData

;

// K线数组结构
typedef struct {
    KLineData* data;
    int count;
    int capacity;
} KLineArray;

// ========== 基本操作 ==========
KLineArray* kline_array_create(int initial_capacity);
void kline_array_destroy(KLineArray* arr);
void kline_array_add(KLineArray* arr, KLineData kline);
KLineData kline_array_get(KLineArray* arr, int index);
int kline_array_count(KLineArray* arr);
void kline_array_clear(KLineArray* arr);

// ========== 计算工具 ==========
void kline_calculate_range(KLineArray* arr, double* min_price, double* max_price);
double kline_calculate_ma(KLineArray* arr, int index, int period);

// ========== 生成随机数据 ==========
void generate_random_klines(KLineArray* arr, int count);
//=======从文件中获取k线数据==========
RecordArray* generate_FormData_klines(KLineArray* arr,int* shuffledArray,RecordArray* arr_records);
//=================================
int add_K(int price, int red, int blue,KLineArray* arr);

#ifdef __cplusplus
}
#endif

#endif // KLINE_CORE_H