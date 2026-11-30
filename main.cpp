#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <cctype>
#include <sys/stat.h>
#include <assert.h>

#include "onegin.h"

int main(int argc, char** argv)
{
    const char* nameFileIn = {};
    const char* nameFileOut = {};

    if (argc == 1)
    {
        nameFileIn = "t.txt";
        nameFileOut = "oneginAll.txt";
    }
    else if (argc == 2)
    {
        nameFileIn = argv[1];
        nameFileOut = "oneginAll.txt";
    }
    else if (argc >= 3)
    {
        nameFileIn = argv[1];
        nameFileOut = argv[2];
    }
    
    char** indexBase = NULL;
    char** indexStanQ = NULL;
    char** indexMyQ = NULL;

    printf("goB");
    int numberOfElements = readFromFile(nameFileIn, &indexBase);
    printf("goFur");
    char* buffer = indexBase[0];

    indexStanQ = (char**)calloc(numberOfElements, sizeof(char*));
    indexMyQ = (char**)calloc(numberOfElements, sizeof(char*));
    
    for (int i = 0; i < numberOfElements; i++)
    {
        indexStanQ[i] = indexBase[i];
        indexMyQ[i] = indexBase[i];
    }

    qsort(indexStanQ, numberOfElements, 8, compareFunc);

    basicQsort(indexMyQ, numberOfElements, 8, compareFuncDiffrent);

    saveText(nameFileOut, indexStanQ, 1);
    saveText(nameFileOut, indexMyQ, 0);
    saveText(nameFileOut, indexBase, 0);

    getchar();
    free(buffer);
}
