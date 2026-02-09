#include<stdio.h>
int main(){
FILE *fptr;
fptr = fopen("newfile.txt","w");
if(fptr == NULL){
printf("Error opening file ");
return 1;
}
fprintf(fptr,"Hello this is a new file");
fclose(fptr);
return 0;
}
