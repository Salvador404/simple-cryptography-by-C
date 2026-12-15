#include <stddef.h>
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
enum STATE {
    READING_NAME,
    READING_AGE
};
//---------------------------------------//
int machine(char *,struct Data *,enum STATE , int* , char *);
//---------------------------------------//
int parser(const char*,struct Data*,size_t);
//---------------------------------------//
int record_counter(const char *);
//---------------------------------------//
char *slice(char*,char*);
//---------------------------------------//
size_t pop_array(char*,char*);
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
    int records=record_counter(name);
    if (records==-1){
        fprintf(stderr,"\nError in counting records!\n");
        exit(1);
    }
    struct Data *list=malloc(records * sizeof(struct Data));
    if (!list){
        fprintf(stderr,"\nError in allocating memmory(malloc Error)!\n");
        exit(1);
    }
    size_t size=10;//this part is temp bcs im going to find a better way insted of hardcoded buffer size
    
    if(!(parser(name, list, size))){
        fprintf(stderr,"\nError in parser!\n");
        exit(1);
    }


    ///-----------
    
    free(list);
    return 0;
}
///-------------------------------------------------------------///


///*************************************************************///

int parser(const char *name ,struct Data *list, size_t buff_size ){
    FILE *file;
    file=fopen(name,"r");
    if (!file){
        return -1;
    }
    char buffer[buff_size];
    char backup[2*buff_size +1];
    size_t size;
    int i=0;//counter
    char extend[21];   
    size_t total=0;
    enum STATE State=READING_NAME;
    do{
        size=fread(buffer,sizeof(char),sizeof(buffer)/sizeof(char),file);    
        

        char use_buff[buff_size+1];
        strcpy(use_buff,buffer);
        char *SWITCH=strstr(use_buff,":");
        if (!SWITCH){
            strncat(backup,use_buff,buff_size);
        }else{
            enum STATE tmp=READING_AGE;
            machine(use_buff,list,tmp,&i,extend);
        }
        total+=size;
    }while(size==10);
}

///-------------------------------------------------------------///

int  record_counter(const char *name  ){
    FILE *file;
    file=fopen(name,"r");
    if (!file)
        return -1;
    int lines=0;
    int ch;
    int temp[2]={-1,-1};
    while((ch=fgetc(file)) != EOF){
        if(temp[0]==-1){
            temp[0]=ch;
            continue;
        }else if(temp[0]!=-1 &&temp[1]==-1) {
            temp[1]=ch;
            if (temp[0]!=temp[1] && temp[1]=='\n')
                lines++;
            continue;
        }else{
            int tmp=temp[1];
            temp[1]=ch;
            temp[0]=tmp;
        }
        if(temp[0]!=temp[1] && temp[1]=='\n'){
            lines ++;
        }
    }
    if (temp[0]==-1)
        goto Empty;        
    if (temp[1]!='\n')
        lines ++;

    fclose(file);
    return lines;
Empty:
    fclose(file);
    return -2;
};

///-------------------------------------------------------------///

size_t  pop_array(char *array, char *point){
    char temp[20];
    strcpy(temp,array);
    memset(array,0,strlen(array));
    strcpy(array,point+1);
    return strlen(array);
}

///-------------------------------------------------------------///

int machine(char *buffer, struct Data *list,enum STATE State_out, int *num,char *extend){
    enum STATE State_in=State_out;
    char backup[2*sizeof(buffer)+1];
    strncat(backup,extend,sizeof(extend));
    while(1){
        if (State_in==READING_NAME){
            strncat(backup,buffer,sizeof(buffer));   
            char *point=strstr(backup,":");
            if (point){
                list[*num].name=malloc(sizeof(buffer)*2+1);
                strcpy(list[*num].name,slice(backup,point));
                size_t end=pop_array(backup,point);
                State_in=READING_AGE;
                if (strstr(backup,"\n")){
                    continue;
                }else{
                    strncat(extend,backup,end);
                    break;
                }
            }
            
        }else{
            strncat(backup,extend,sizeof(extend));
            char *point=strstr(backup,"\n");
            if (point){
                char **endptr;
                int age=strtol(slice(backup,point),endptr,10);
                list[*num].age=age;
                int end=pop_array(backup,point);
                State_in=READING_NAME;
                (*num)++;
                if(strstr(backup,":")){
                    continue;
                }else{
                    strncat(extend,backup,end);
                    break;
                }
            }
        }
    }
}

///-------------------------------------------------------------///

char *slice(char *src ,char *des){
    char *pack;
    int len=src - des -1;
    memcpy(pack,src,len);
    return pack;
}

///*************************************************************///
