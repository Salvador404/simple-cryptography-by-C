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
int parser(const char*,struct Data*,size_t);
//---------------------------------------//
int record_counter(const char *);
//---------------------------------------//
char * pop_array(char*,char*);
///*************************************///
#define NULL_CHAR '\n'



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
    struct Data *list=malloc(records * sizeof(struct Data));
    if (!list){
        fprintf(stderr,"\nError in allocating memmory(malloc Error)!\n");
        exit(1);
    }
    size_t size=10;//this part is temp bcs im going to find a better way insted of hardcoded buffer size
    
    if(parser(name, list, size)){}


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
    //char backup[2*buff_size +1];
    size_t size;
    int i=0;//counter
        
    size_t total=0;
    enum STATE State=READING_NAME;
    do{
        size=fread(buffer,sizeof(char),sizeof(buffer)/sizeof(char),file);    
        

        char use_buff[buff_size+1];
        strcpy(use_buff,buffer);use_buff[buff_size]='\0';
        char *SWITCH=strstr(use_buff,":");
        if (!SWITCH){
            strncat(backup,use_buff,buff_size); 
        }else{
            strncat(backup,use_buff,buff_size);
            if (State == READING_NAME){
               list[i].name=malloc(21);
               char carry[2*buff_size];
               strcpy(list[i].name,backup);
               State=READING_AGE;
               char *endl=strstr(use_buff,"\n");
               if (endl==use_buff[buff_size]){

               }
            }else{
                char **endptr;
                list[i].age=strtol(backup,endptr,10);//Handel error later
                State=READING_NAME;
                i++;
            }
             
        }
        total+=size;
    }while(size==10);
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
    rewind(file);
};




char * pop_array(char *array, char *point){
    char temp[20];
    strcpy(temp,array);
    memset(array,0,strlen(array));
    strcpy(array,point);
    return array;
}



int machine(char *buffer, struct Data *list,enum STATE State, int *num,char *extend){
    char backup[2*sizeof(buffer)+1];
    strncat(backup,extend,sizeof(extend));
    while(1){
        if (State==READING_NAME){
            strncat(backup,buffer,sizeof(buffer));   
            char *point=strstr(backup,":");
            
            list[*num].name=malloc(sizeof(buffer)*2+1);
            strcpy(list[*num].name,slice(backup,point));
            
        }else{
            strncat(backup,extend,sizeof(extend));
            char *point=strstr(backup,"\n");
            char **endptr;
            int age=strtol(slice(backup,point),endptr,10);
            list[*num].age=age;
        }
    }
}





char *slice(char *src ,char *des){
    char *pack;
    int len=src - des -1;
    memcpy(pack,src,len);
    return pack;
}
