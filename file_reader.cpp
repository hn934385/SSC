
#define _CRT_SECURE_NO_WARNINGS
#include "file_reader.h"

#define MAX_LINE 1024
#define MAX_FIELDS 10



// 打印单条记录
void print_recordByIndex(DataRecord *record, int index) {
    printf("记录 %d:\n", index);
    printf("  编号: %s\n", record->id);
    printf("  数字: %d, %d, %d, %d, %d\n", 
           record->numbers[0], record->numbers[1], 
           record->numbers[2], record->numbers[3], record->numbers[4]);
    printf("  时间: %s\n", record->datetime);
    printf("---\n");
}

RecordArray *readFileData() {
    FILE *file;
    char line[MAX_LINE];
    DataRecord *records = NULL;
    int count = 0;
    int capacity = 1000;  // 初始容量

    RecordArray *arr_records = (RecordArray*)malloc(sizeof(RecordArray));
    
    // 打开文件
    file = fopen("E:/data.txt", "r");
    if (file == NULL) {
        printf("错误: 无法打开文件 data.txt\n");
        printf("请确保文件在当前目录下\n");
        return NULL;
    }
    
    // 分配初始内存
    records = (DataRecord*)malloc(capacity * sizeof(DataRecord));
    if (records == NULL) {
        printf("错误: 内存分配失败\n");
        fclose(file);
        return NULL;
    }
    
    printf("开始读取文件 data.txt ...\n\n");
    
    // 逐行读取
    while (fgets(line, sizeof(line), file)) {
        // 跳过空行
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        
        // 去除行尾的换行符
        line[strcspn(line, "\n\r")] = '\0';
        
        // 如果内存不够，重新分配
        if (count >= capacity) {
            capacity *= 2;
            records = (DataRecord*)realloc(records, capacity * sizeof(DataRecord));
            if (records == NULL) {
                printf("错误: 内存重新分配失败\n");
                fclose(file);
                return NULL;
            }
        }
        
        // 使用sscanf解析行
        // 格式: [制表符]编号[制表符]数字1,数字2,数字3,数字4,数字5[制表符]日期时间
        char num_str[50];
        int result = sscanf(line, "%*[ \t]%19s%*[ \t]%49s%*[ \t]%29s",
                            records[count].id, num_str, records[count].datetime);
        
        if (result == 3) {
            // 解析5个数字 (用逗号分隔)
            char *token = strtok(num_str, ",");
            int i = 0;
            int num =0;
            while (token != NULL && i < 5) {
                records[count].numbers[i] = atoi(token);
                token = strtok(NULL, ",");

                //把数组内的数字按对应位置求和
                if(i==1){
                    num+= records[count].numbers[i]*1000;
                };
                 if(i==2){
                    num+= records[count].numbers[i]*100;
                };
                if(i==3){
                    num+= records[count].numbers[i]*10;
                };
                if(i==4){
                    num+= records[count].numbers[i]*1;
                };
               

                i++;
            }
             records[count].num = num;
            count++;
        }
    }
    
    fclose(file);
    
    // 输出统计信息
    printf("成功读取 %d 条记录\n\n", count);
    
    // 如果记录超过10条，显示更多信息
    if (count > 10) {
        printf("... 共 %d 条记录 ...\n\n", count);
    }
    
    // 显示最后5条记录
    if (count > 10) {
        printf("=== 最后5条记录示例 ===\n\n");
        for (int i = 0; i <5; i++) {
            print_recordByIndex(&records[i], i + 1);
        }
    }
  
    arr_records->data=records;
    arr_records->size=count;
    arr_records->capacity=capacity;
    
    return arr_records;
}

