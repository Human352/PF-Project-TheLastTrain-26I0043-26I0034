#include <iostream>
#include "util.h"
using namespace std;
//clampInt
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
//trimWhitespace
void trimWhitespace(char* str)
{
    if (str == nullptr || str[0] == '\0'){
        return;
    }
    int i = 0;   // start of string
    while(str[i] != '\0' &&  (str[i] == ' ' || str[i] == '\r' || str[i] == '\n' || str[i] == '\t'))
    {
        i += 1;
    }
    if (str[i] == '\0')
    {
        str[0] = '\0';
        return;
    }   
    int j = i;     // end of string
    while (str[j] != '\0')
    {
        j += 1;
    }
    int l = j - 1;   // last character of string
    while (l >= i && (str[l] == ' ' || str[l] == '\t' || str[l] == '\r' || str[l] == '\n'))
    {
        l -= 1;
    }
    if (i > 0)
    {
        int p = 0; // where to write: position
        int g = i; // what to write: position
        while (g <= l)
        {
            str[p] = str[g];
            p += 1;
            g += 1;
        }
        str[p] = '\0';
    }   
    else 
    {
        str[l+1] = '\0';
    }
}
//stringEquals
bool stringEquals(const char* a, const char* b)
{
    if(a == b)
    {
        return 1;
    }
    if(a == nullptr || b == nullptr)
    {
        return 0;
    }
    int i=0;
    while(a[i]!='\0' && b[i]!='\0')
    {
        if (a[i] != b[i])
        {
            return 0;
        }
        i++;
    }
return (a[i]=='\0' && b[i]== '\0');
}
// printHeader
void printHeader(const char* title)
{
    for (int i = 0; i < 46; i++)
    {
        cout << "=";
    }
    cout << endl << title << endl;
    for (int i = 0; i < 46; i++)
    {
        cout << "=";
    }
    cout << endl;
}
// clearScreen
void clearScreen()
{
    cout << "\033[2J\033[H"; // 033 octal of esc key
}
