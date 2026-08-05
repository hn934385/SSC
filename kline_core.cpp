#include "kline_core.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "basic_array.h"
#include "record_array.h"
#include "file_reader.h"

// ========== 创建和销毁 ==========

KLineArray* kline_array_create(int initial_capacity) {


    KLineArray* arr = (KLineArray*)malloc(sizeof(KLineArray));
    if (!arr) return NULL;

    arr->data = (KLineData*)malloc(sizeof(KLineData) * initial_capacity);
    if (!arr->data) {
        free(arr);
        return NULL;
    }

    arr->count = 0;
    arr->capacity = initial_capacity;
    return arr;
}

void kline_array_destroy(KLineArray* arr) {
    if (!arr) return;
    if (arr->data) free(arr->data);
    free(arr);
}

// ========== 数据操作 ==========

void kline_array_add(KLineArray* arr, KLineData kline) {
    if (!arr) return;

    if (arr->count >= arr->capacity) {
        int new_capacity = arr->capacity * 2;
        KLineData* new_data = (KLineData*)realloc(arr->data, sizeof(KLineData) * new_capacity);
        if (!new_data) return;
        arr->data = new_data;
        arr->capacity = new_capacity;
    }

    arr->data[arr->count++] = kline;
}

KLineData kline_array_get(KLineArray* arr, int index) {
    KLineData empty = {0, 0, 0, 0, 0, 0};
    if (!arr || index < 0 || index >= arr->count) return empty;
    return arr->data[index];
}

int kline_array_count(KLineArray* arr) {
    return arr ? arr->count : 0;
}

void kline_array_clear(KLineArray* arr) {
    if (!arr) return;
    arr->count = 0;
}

// ========== 计算工具 ==========

void kline_calculate_range(KLineArray* arr, double* min_price, double* max_price) {
    if (!arr || arr->count == 0) {
        *min_price = 0;
        *max_price = 0;
        return;
    }

    *min_price = arr->data[0].low;
    *max_price = arr->data[0].high;

    for (int i = 1; i < arr->count; i++) {
        if (arr->data[i].low < *min_price) *min_price = arr->data[i].low;
        if (arr->data[i].high > *max_price) *max_price = arr->data[i].high;
    }
}

double kline_calculate_ma(KLineArray* arr, int index, int period) {
    if (!arr || arr->count == 0 || index < 0 || index >= arr->count) {
        return 0;
    }

    int start = index - period + 1;
    if (start < 0) start = 0;

    double sum = 0;
    int count = 0;
    for (int i = start; i <= index; i++) {
        sum += arr->data[i].close;
        count++;
    }

    return count > 0 ? sum / count : 0;
}

// ========== 生成随机数据 ==========

void generate_random_klines(KLineArray* arr, int count) {
    if (!arr) return;

    srand((unsigned int)time(NULL));

    double price = 100.0;
    int64_t base_time = 1704067200;

    for (int i = 0; i < count; i++) {
        KLineData kline;

        double change = (rand() % 400 - 200) / 10000.0;
        double open = price;
        double close = price * (1 + change);
        if (close < 1.0) close = 1.0;

        double high = (open > close ? open : close) * (1.0 + (rand() % 50) / 10000.0);
        double low = (open < close ? open : close) * (1.0 - (rand() % 50) / 10000.0);

        if (high < open) high = open * 1.001;
        if (high < close) high = close * 1.001;
        if (low > open) low = open * 0.999;
        if (low > close) low = close * 0.999;

        kline.open = open;
        kline.high = high;
        kline.low = low;
        kline.close = close;
        kline.volume = (rand() % 10000) + 1000;
        kline.time = base_time + i * 60;

        kline_array_add(arr, kline);
        price = close;
    }
}
#define HJN_TOP    300
#define HJN_LOV    -300
int add_K(int price, int red, int blue,KLineArray* arr,double num) {

    KLineData g_kline;

    //添加红点
    for (int i = 1;i <= red;i++) {
        KLineData g_kline;
        double change = HJN_TOP;
        double open_p = price;
        double close_p = price + change;
        g_kline.open = open_p;
        g_kline.close = close_p;
        g_kline.high = close_p;
        g_kline.low = open_p;
        g_kline.value = num;
        price = close_p;
        kline_array_add(arr, g_kline);
    }
    //最后添加一个绿点
    double change = HJN_LOV;
    double open_p = price;
    double close_p = price + change;
    g_kline.open = open_p;
    g_kline.close = close_p;
    g_kline.high = close_p;
    g_kline.low = open_p;
    g_kline.value = num;
    price = close_p;
    kline_array_add(arr, g_kline);
    return price;


}
void reverseRecordArray(RecordArray* arr_records) {
    if (!arr_records->data || arr_records->size <= 1) return;

    int left = 0;
    int right = arr_records->size - 1;

    while (left < right) {
        // 交换左右两边的元素
        DataRecord temp = arr_records->data[left];
        arr_records->data[left] = arr_records->data[right];
        arr_records->data[right] = temp;
        left++;
        right--;
    }
}

// 从data文件中获取arr 数据
RecordArray* generate_FormData_klines(KLineArray* arr,int* shuffledArray,RecordArray* arr_records) {
    if (!arr) return nullptr;

    //获取data文件中的数据

    int size = 10000;

    int shuffled_index[] = { 5000, 7500, 8750, 9375, 9688,9844,9922,9961,9981,9991,9996 };   //随机数组的分组角标  0--11  1--21  2--31
    if(arr_records->size == 0){//第一次从文件中读取历史数据，以后更新数据不在从文件中读取。
        arr_records = readFileData();

        reverseRecordArray(arr_records);  //读取数据后对数据进行翻转。

    }


    printf("... 共 %d 条 记 录 ...\n\n", arr_records[0].data);

    int  shuff_index = 0;
    double  price =100.0;
    for (int i =0;i <arr_records->size;i++) {

        shuff_index = 0; //下一组开始将其置0
        for (int n = 9999;n > 4999;n--) {
            if (arr_records->data[i].num == shuffledArray[n]) {

                shuff_index = n;
            }

        }
        if (shuff_index == 0) {  // 一个绿点
            KLineData g_kline;
            double change = HJN_LOV;
            double open_p = price;
            double close_p = price + change;
            g_kline.open = open_p;
            g_kline.close = close_p;
            g_kline.high = open_p;
            g_kline.low = close_p;
            g_kline.value =(double) arr_records->data[i].num;
            kline_array_add(arr, g_kline);

            price = close_p;

        }

        if (shuff_index >= 5000 && shuff_index < 7500) {  // 一个绿点
            price = add_K(price, 1, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 7500 && shuff_index < 8750) {  // 一个绿点
            price = add_K(price, 2, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 8750 && shuff_index < 9375) {  // 一个绿点
            price = add_K(price, 3, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9375 && shuff_index < 9688) {  // 一个绿点
            price = add_K(price, 4, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9688 && shuff_index < 9844) {  // 一个绿点
            price = add_K(price, 5, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9844 && shuff_index < 9922) {  // 一个绿点
            price = add_K(price, 6, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9922 && shuff_index < 9960) {  // 一个绿点
            price = add_K(price, 7, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9960 && shuff_index < 9979) {  // 一个绿点
            price = add_K(price, 8, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9979 && shuff_index < 9990) {  // 一个绿点
            price = add_K(price, 9, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9990 && shuff_index < 9995) {  // 一个绿点
            price = add_K(price, 10, 1,arr,(double) arr_records->data[i].num);
        }
        if (shuff_index >= 9995 && shuff_index < 9999) {  // 一个绿点
            price = add_K(price, 11, 1,arr,(double) arr_records->data[i].num);
        }


    }

     printf("... 共 %d 条 记 录 ...\n\n", arr_records->size);
    return arr_records;

}