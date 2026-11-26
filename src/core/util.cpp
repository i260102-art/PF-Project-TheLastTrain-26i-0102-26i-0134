#include "util.h"
// Primitive helper utilities, clamping, and screen control
#include<iostream>
using namespace std;
int clampInt(int val, int minVal, int maxVal) {
    if(val<minVal)
    return minVal;
else if(val>maxVal)
return maxVal;
else
return val;
}
void trimWhitespace(char* str) {
    if(!str)
    return;
int start=0;
while(str[start]==' '||str[start]=='\t'||str[start]=='\r'||str[start]=='\n')
start++;
int len=0;
while(str[len]!='\0')
len++;
int end=len-1;
while(end>=start&&(str[end]==' '||str[end]=='\t'||str[end]=='\r'||str[end]=='\n'))
end--;
int i=0;
while(start+i<=end) {
str[i]=str[start+i];
i++;
}
str[i]='\0';
}
bool stringEquals(const char* a, const char* b) {
    if(!a||!b)
    return false;
int i=0;
while(a[i]!='\0'&&b[i]!='\0'){
    if(a[i]!=b[i])
    return false;
i++;
}
return a[i]==b[i];
}
void printHeader(const char* title) {
    if(!title)
    return;
for(int i=0; i<40; i++){
    cout<<"=";
    
}
cout<<endl;
cout<<" "<<title<<endl;
for(int i=0; i<40; i++){
    cout<<"=";
    
}
 cout<<endl;
}

void clearScreen() {
    for(int i=0; i<40; i++)
    cout<<endl;
}