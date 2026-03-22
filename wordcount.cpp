#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 统计字符数（包括空格、制表符、换行符）
int count_chars(FILE* file) {
    int count = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        count++;
    }
    return count;
}

// 统计单词数（空格或逗号分隔）
int count_words(FILE* file) {
    int count = 0;
    char ch;
    int in_word = 0; // 标记是否在单词中

    while ((ch = fgetc(file)) != EOF) {
        if (ch == ' ' || ch == ',') {
            if (in_word) {
                count++;
                in_word = 0;
            }
        }
        else {
            in_word = 1;
        }
    }

    // 处理文件末尾的单词
    if (in_word) {
        count++;
    }

    return count;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s [-c|-w] filename\n", argv[0]);
        return 1;
    }

    char* option = argv[1];
    char* filename = argv[2];

    // ?? 替换 fopen 为 fopen_s，增加错误处理逻辑
    FILE* file;
    errno_t err = fopen_s(&file, filename, "r");
    if (err != 0 || file == NULL) { // 同时检查 fopen_s 返回值和文件指针有效性
        perror("Error opening file");
        return 1;
    }

    if (strcmp(option, "-c") == 0) {
        int chars = count_chars(file);
        printf("字符数：%d\n", chars);
    }
    else if (strcmp(option, "-w") == 0) {
        int words = count_words(file);
        printf("单词数：%d\n", words);
    }
    else {
        fprintf(stderr, "Invalid option: %s\n", option);
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}