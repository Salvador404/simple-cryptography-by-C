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
/*enum STATE {
    STATE_NAME,
    STATE_AGE
    };*/
//---------------------------------------//
int machine(char *,struct Data *, int* , char *,size_t);
//---------------------------------------//
int parser(const char*,struct Data*,size_t);
//---------------------------------------//
int record_counter(const char *);
//---------------------------------------//
int slice(char*,char*,char *,size_t);
//---------------------------------------//
void printer(struct Data*,int);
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
    
    printer(list,records);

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
    char buffer[buff_size];///------->main buffer
    //char backup[2*buff_size +1];
    size_t size;
    int i=0;//counter
    size_t extend_size=2*buff_size+2;
    char extend[extend_size];extend[0]='\0';   
    //enum STATE State=READING_NAME;
    do{
        size=fread(buffer,sizeof(char),sizeof(buffer)/sizeof(char),file);    
        

        char use_buff[buff_size+1];
        memcpy(use_buff,buffer,size);use_buff[size]='\0';
            
        machine(use_buff,list,&i,extend,extend_size);
        
    }while(size==10);

    
    fclose(file);
    return 1;
}

///-------------------------------------------------------------///

int  record_counter(const char *name  ){
    FILE *file;
    file=fopen(name,"r");
    if (!file)
        return -1;
    int lines=0;
    int ch_count=0;
    int ch;
    int temp[2]={-1,-1};
    while((ch=fgetc(file)) != EOF){
        if (ch!='\n'){
            ch_count++;
        }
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
        if(temp[0]!='\n' && temp[1]=='\n'){
            lines ++;
        }
    }
    if (temp[0]==-1 ||temp[1]==-1 || ch_count<3)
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
    char temp[21];
    strcpy(temp,point+1);
    strcpy(array,temp);
    return strlen(array);
}

///-------------------------------------------------------------///

int machine(char *buffer, struct Data *list, int *num, char *extend, size_t ex_size){
    //enum STATE State_in;
    int case_state=-1;
    size_t unit_size=21;
    char unit[unit_size];
    char working_buffer[2*ex_size+1];
   
    strcpy(working_buffer,extend);
    strncat(working_buffer,buffer,strlen(buffer));
    extend[0]='\n';
 while(1){
       /* char temp[21];
        strcpy(temp,buffer);
        strcpy(buffer,extend);
        strncat(buffer,temp,strlen(temp));
        */
        char *Switch_t=strstr(working_buffer,":");  
        char *Switch_n=strstr(working_buffer,"\n");  
        //int flag=0; 
        while(1){
            
            if (!Switch_t && !Switch_n){
                case_state=1;
            }else if(Switch_t && !Switch_n){
                case_state=2;
            }else if (!Switch_t && Switch_n){
                case_state=3;
            }else{
                case_state=4;
            }

            switch (case_state){
                case 1:
                    strncat(extend,working_buffer,strlen(working_buffer));            
                    //flag=1;
                    return 1;
                
                case 2:
                    if (!(slice(working_buffer, Switch_t, unit, unit_size))){
                        return 0;//error
                    }
                    list[*num].name=malloc(strlen(unit));
                    strcpy(list[*num].name,unit);
                    pop_array(working_buffer,Switch_t);
                    
                    continue;
                
                case 3:
                    if (!(slice(working_buffer,Switch_n,unit,unit_size))){
                        return 0;//error
                    }
                    char *endptr;
                    int Age=strtol(unit,&endptr,10);
                    if(endptr==unit){
                        return 0;//error
                    }else{
                        list[*num].age=Age;
                        (*num)++;
                        pop_array(working_buffer,Switch_n);
                        continue;
                    }

                case 4:
                    if (Switch_t < Switch_n){
                        case_state=2;
                    }else {
                        case_state=3;
                    }
                   continue; 

            }
                
        }
        

    }

}
/*  //first version of state machine //
    char backup[2*sizeof(buffer)+1];
    strncat(backup,extend,strlen(extend));
    while(1){
        if (State_in==READING_NAME){
            strncat(backup,buffer,strlen(buffer));   
            char *point=strstr(backup,":");
            if (point){
                size_t unit_size=2*sizeof(buffer)+1;
                char unit[unit_size];
                if (!(slice(backup,point,unit,unit_size))){
                    return 0;//error
                }
                list[*num].name=malloc(sizeof(buffer)*2+1);
                strcpy(list[*num].name,unit);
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
            strncat(backup,extend,strlen(extend));
            char *point=strstr(backup,"\n");
            if (point){
                char **endptr;
                size_t unit_size=2*sizeof(buffer)+1;
                char unit[unit_size]; 
                if (!(slice(backup,point,unit,unit_size))){
                    return 0;//error
                };
                int age=strtol(unit,endptr,10);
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
    */

///-------------------------------------------------------------///

int slice(char *src ,char *des,char *out,size_t size_out){
    int len=des-src;
    if (len < 0 || (size_t)len >= size_out) 
        return 0;
    memcpy(out,src,len);
    out[len]='\0';
    return 1;
}

///*************************************************************/// 
/// a function for checking entry vallidation and main health(fk it .just a printer XD)///
void printer(struct Data *list,int count){
    printf("%c",'\n');
    for ( int i=0 ; i<count ; i++ ){
        printf("%s",list[i].name);
        printf("%4c",':');
        printf("%d\n",list[i].age);
    }

}
///*************************************************************/// 
