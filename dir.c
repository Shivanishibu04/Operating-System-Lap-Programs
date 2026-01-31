#include<stdio.h>
#include<dirent.h>
#include<unistd.h>

int main(){
    DIR *directory;
    struct dirent *entry;
    directory = oppendir("/home/nwlab16/Shivani");
    if(directory == NULL){
        perror("oppendir");
        return 1;
    }
    while((entry = readdir(directory)) != NULL){
        printf("%s\n",entry->d_name);
    }
    closedir(directory);
    return 0;
}