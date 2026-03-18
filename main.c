#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int countCharacters(FILE *file) {
    int count = 0;
    int ch;
    // 读取所有字符
    while ((ch = fgetc(file)) != EOF) {
        count++;
    }
    rewind(file); // 重置文件指针
    return count;
}

int countWords(FILE *file) {
    int count = 0;
    int inWord = 0; // 状态标志：是否正在读取一个单词
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        // 如果是空格或逗号，则标记单词结束
        if (ch == ' ' || ch == ',') {
            if (inWord) {
                inWord = 0;
                count++;
            }
        } else {
            // 当前字符不是分隔符
            if (!inWord) {
                inWord = 1;
            }
        }
    }
    // 文件末尾没有分隔符
    if (inWord) {
        count++;
    }
    rewind(file);
    return count;
}

int main(int argc, char *argv[]) {
    // 检查参数数量是否正确
    if (argc != 3) {
        fprintf(stderr, "用法: %s [-c|-w] <文件名>\n", argv[0]);
        return 1;
    }

    char *parameter = argv[1];
    char *filename = argv[2];

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("无法打开文件");
        return 1;
    }

    int result = 0;
    if (strcmp(parameter, "-c") == 0) {
        result = countCharacters(file);
        printf("字符数：%d\n", result);
    } else if (strcmp(parameter, "-w") == 0) {
        result = countWords(file);
        printf("单词数：%d\n", result);
    } else {
        fprintf(stderr, "参数错误，请使用 -c 或 -w。\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}