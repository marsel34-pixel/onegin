#include "stringFunc.h"

char lower(char a)
{
    if (a >= 'a')
    {
        return a - 'a' +'A';
    }
    return a;
}

bool isAlpha(char a)
{
  
    return (a>='a' && a<='z') || (a>='A' && a<='Z');
    
}
void deleteEnterFromstr(char* a)
{
    assert(a);
    int i = 0;
    while (a[i] != 0)
    {
        if(a[i] == '\n')
        {
            a[i] = 0;
        }
        i++;
    }
}

int checkForEmpty(char* str)
{
    assert(str);
    int i = 0;
    while (str[i] != 0 && str[i] != '\n')
    {
        if (isAlpha(str[i++]))
        {
            return 1;
        }
    }
    return 0;
}
char* strcpyMy(char *dest, const char *str)
{
    assert(dest);
    assert(str);

    int i = 0;
    while (str[i]!='\0')
    {
        dest[i] = str[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}

size_t strlenMy(const char *str)
{
    assert(str);
    int i = 0;
    while (str[i]!='\0')
    {
        i++;
    }
    return i;
}

char* strdupMy(char* str)
{
    assert(str);
    char* pointer = (char*)malloc(strlenMy(str) + 1);
    strcpyMy(pointer, str);
    return pointer;
}


int putsMy(const char *str)
{
    assert(str);
    int i = 0;
    while (str[i]!='\n' || str[i] != '\0')
    {
        putchar(str[i]);
        i++;
    }
    putchar('\n');
    return 1;
}
char* copyStr(char* str, const char* inp)
{
    assert(str);
    assert(inp);
    
    int i = 0;
    while (inp[i] != 0)
    {
        str[i++] = inp[i];
    }
    str[i] = 0;
    return str;
}