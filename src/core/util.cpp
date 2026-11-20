#include <iostream>
#include "util.h"
using namespace std;

int clampInt(int val, int minVal, int maxVal)
{
    if(val < minVal)
	{
		return minVal;
	}
	else if(val > maxVal)
	{
		return maxVal;
	}
	else
	{
		return val;
	}
}
void trimWhitespace(char* str)
{

}
bool stringEquals(const char* a, const char* b)
{
    if(a == b)
    {
        return true;
    }
    if(a == NULL || b == NULL)
    {
        return false;
    }
    int i=0;
    while(a[i]!='\0' && b[i]!='\0')
    {
        if (a[i] != b[i])
        {
            return false;
        }
        i++;
    }
return (a[i]=='\0' && b[i]== '\0');
}
void printHeader(const char* title)
{
    for (int i = 0; i < 21; i++)
    {
        cout << "=";
    }
    cout << endl << title << endl;
    for (int i = 0; i < 21; i++)
    {
        cout << "=";
    }
    cout << endl;
}


void clearScreen()
{
    cout << "\033[2J\033[H"; // 033 octal of esc key
}
