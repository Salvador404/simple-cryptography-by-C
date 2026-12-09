#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

///*************************************///
struct Data{
    char *name;
    int age;
};
//---------------------------------------//
int process(const char*,struct Data *);
///*************************************///




///-------------------------------------------------------------///
int main(){
    FILE *file;
    char *name="data.txt";
    file=fopen(name,"r");
    if(!file){
        fprintf(stderr,"\nError in opening the file!\n");
        exit(1);
    }
    struct stat file_info;
    if (stat(name,&file_info)){
        fprintf(stderr,"\nError in getting the file info!\n");
        exit(1);
    }
    size_t file_size=file_info.st_size;
    char *file_content=malloc(file_size);
    if (!file_content){
        fprintf(stderr,"\nError in allocating memmory(malloc Error)!\n");
        exit(1);
    }
    char buffer[file_info.st_blksize];
    size_t size;
    size_t total=0;
    do{
        size=fread(buffer,sizeof(char),sizeof(buffer)/sizeof(char),file);
        memcpy(file_content+total , buffer , size);
        total+=size;
    }while(size == file_info.st_blksize);
    ///-----------
    
    free(file_content);
    return 0;
}
///-------------------------------------------------------------///


///*************************************************************///
//int process(const char *text , struct Data *data ){

//};


///*************************************************************///

enum STATE {
    READING_NAME,
    READING_AGE
};




int parser(const char *name , ){

}



int record_counter(const char *name  ){
    FILE *file;
    file=fopen(name,"r");
    if (!file)
        return -1;
    long lines=0;
    int ch;
    int temp=-1;
    while((ch=fgetc(file)) != EOF){
        if (ch=='\n'){
            lines++;
            if (temp==-1){
                temp=ch;
            }else if(temp=='\n'){
                lines--;
            }
            
        }else{
            temp=ch;
        }
        
    }
    if (ch != '\n')
        lines++;
}


