#include "onegin.h"


void saveText(const char* nameFile, char* index[], bool isStart)
{
    assert(nameFile);
    assert(index);

    FILE* f = NULL;
    if (isStart)
    {
        f = fopen(nameFile, "w");
        if (f == NULL)
            assert(0);
    }
    else 
    {
        f = fopen(nameFile, "a");
        if (f == NULL)
            assert(0);
        for(int i = 0; i < betweenFiles; i++)
        {
            fprintf(f, "\n");
        }
    }
    
    for (int i = 0; ; i++)//fix
    {
        if (index[i] == NULL)
        {
            break;
        }
        fprintf(f, index[i]);
    }
    fclose(f);
}

int compareFuncDiffrent(const void* a, const void* b)
{
    char* a1 = *((char**)a);
    char* b1 = *((char**)b);

    int i = strlenMy(a1) - 1;
    int j = strlenMy(b1) - 1;
    
    for (; i > 0 && j > 0; )
    {
        if (!isAlpha(a1[i]))
        {
            i--;
            continue;
        }
        if (!isAlpha(b1[j]))
        {
            j--;
            continue;
        }
       
        if (lower(a1[i]) > lower(b1[j]))
        {
            return 1;
        }
        else if (lower(a1[i]) < lower(b1[j]))
        {
            return -1;
        }
        i--;
        j--;
    }
    return 0;
}

int compareFuncLen(const void* a, const void* b)
{
    char* a1 = *((char**)a);
    char* b1 = *((char**)b);

    int i = strlenMy(a1)-1;
    int j = strlenMy(b1)-1;
    
    if (i>j)
        return 1;
    else if (i<j)
        return -1;
    return 0;
}


void swapvoid(void* a, void* b, int sizeB)
{
    if (sizeB >= sizeof(size_t))
    {//fixz
        size_t buff = 0;
        for (int i = 0; i < sizeB / sizeof(size_t); i++)
        {
            buff = *((size_t*)a);
            *((size_t*)a) = *((size_t*)b);
            *((size_t*)b) = buff;
            a = (void*)((size_t)a+sizeof(size_t));
            b = (void*)((size_t)b+sizeof(size_t));
        }
        char buffer = 0;
        for(int i = 0; i < sizeB % sizeof(size_t); i++)
        {
            buffer = *((char*)a);
            *((char*)a) = *((char*)b);
            *((char*)b) = buffer;
            a = (void*)((size_t)a+1);
            b = (void*)((size_t)b+1);
        }
    }
    else{
        char buffer = 0;
        for(int i = 0; i<sizeB; i++)
        {
            buffer = *((char*)a);
            *((char*)a) = *((char*)b);
            *((char*)b) = buffer;
            a = (void*)((size_t)a+1);
            b = (void*)((size_t)b+1);
        }
    }
}

int basicQsort(void* array, int size, int sizeofBytes, int (*compareFunc)(const void* a, const void* b))
{
    assert(array);

    if(size <= 2)
    {
        return 1;
    }
    int i = size/2;

    int now = 0;
    for (int j = 0; j < size; j++)
    {
        if (compareFunc((void*)((size_t)array + i*sizeofBytes), (void*)((size_t)array + j*sizeofBytes))>=0)
        {
      //      printf("now = %d ", array[j]);
            if (now==i)
            {
                if(j==i)
                {
                    continue;
                }
                swapvoid((void*)((size_t)array + (i+1)*sizeofBytes), (void*)((size_t)array + j*sizeofBytes), sizeofBytes);

                swapvoid((void*)((size_t)array + now*sizeofBytes), (void*)((size_t)array + (i+1)*sizeofBytes), sizeofBytes);
                i++;
            }
            else
            {
                if(j == i)
                {
                    i = now;
                }
                swapvoid((void*)((size_t)array + now*sizeofBytes), (void*)((size_t)array + j*sizeofBytes), sizeofBytes);
            }
            now++;
            if(now>i)
            {
                now = i;
            }
        }
    }
    basicQsort(array, i, sizeofBytes,compareFunc);
    //printf("right ");
    basicQsort((void*)((size_t)array+(i+1)*sizeofBytes), size-i-1, sizeofBytes,  compareFunc);
    return 1;
}

int readFromFile(const char* nameFile, char*** index)
{
    assert(nameFile);
    assert(index);

    int file = open(nameFile, O_RDONLY | _O_BINARY);    

    if (file == -1)
    {
        printf("cant open file");
        assert(0);
    }
    int sizeIndexArray = startSizeOfIndexArray;
    (*index) = (char**)calloc(sizeIndexArray, sizeof(char**));
    struct stat fileStat= {};
    stat(nameFile, &fileStat);

    char* buffer = (char*)calloc(fileStat.st_size + 2, 1);
    
    read(file, buffer, fileStat.st_size);

    int numberOfStr = 1;
    (*index)[0] = buffer;
    printf("here");
    for (int i = 0; i < fileStat.st_size; i++)
    {
        if (buffer[i] == '\n')
        {
            buffer[i] = '\0';
            (*index)[numberOfStr] = buffer + i + 1;
            if(checkForEmpty((*index)[numberOfStr]))
            {
                numberOfStr++;
                if (numberOfStr > sizeIndexArray-10)
                {
                    sizeIndexArray *= 2;
                    (*index) = (char**)realloc(*index, sizeIndexArray * sizeof(char*));
                }
            }
        }
        else if(buffer[i] == '\r')
        {
            buffer[i] = '\n';
        }
    }
    buffer[fileStat.st_size] = '\n';
    buffer[fileStat.st_size + 1] = '\0';
    close(file);
    
    return numberOfStr;
}

int printDebug(char* index[], int size)
{
    assert(index);
    
    for (int i = 0; i < size; i++)
    {
        if (index[i] == NULL)
        {
            break;
        }
        printf("%s", index[i]);
    }
    return 0;
}

int compareFunc(const void* a, const void* b)
{
    char* a1 = *((char**)a);
    char* b1 = *((char**)b);

    int i = 0;
    int j = 0;


    for (; i < maxStrLen && j < maxStrLen; )
    {
        if (!isAlpha(a1[i]))
        {
            i++;
            continue;
        }
        if (!isAlpha(b1[j]))
        {
            j++;
            continue;
        }
       
        if (lower(a1[i]) > lower(b1[j]))
        {
            return 1;
        }
        else if (lower(a1[i]) < lower(b1[j]))
        {
            return -1;
        }
        i++;
        j++;
    }
    
    return 0;
}

