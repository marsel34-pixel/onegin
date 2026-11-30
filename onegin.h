#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <cctype>
#include <sys/stat.h>
#include <assert.h>
#include "stringFunc.h"

const int maxStrLen = 10000;
const int startSizeOfIndexArray = 100;
const int betweenFiles = 10;
const int maxFileName = 100;


void saveText(const char* nameFile, char* index[], bool isStart);
int compareFuncDiffrent(const void* a, const void* b);
int printDebug(char* index[], int size);
int compareFuncLen(const void* a, const void* b);
int compareFunc(const void* a, const void* b);
int readFromFile(const char* nameFile, char*** index);
int basicQsort(void* array, int size, int sizeofBytes, int (*compareFunc)(const void* a, const void* b));
void swapvoid(void* a, void*b, int sizeB);