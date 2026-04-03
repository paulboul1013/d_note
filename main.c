#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100000

char buffer[SIZE];

void clear_buffer(){
    memset(buffer,0,SIZE);
}

char questions[1000]="What computer science skill should I practice more consistently to become a better engineer?|\
Which weak area in my programming or problem-solving is slowing down my progress the most?|\
What projects should I build to improve both my technical ability and my confidence?|\
How can I write cleaner, more efficient, and more maintainable code than I do now?|\
What study habits or daily actions would help me grow faster in the field of computer science?";

void ask_question(FILE *journal_file){
    static index=0;
    while (questions[index]!='|' && questions[index]!='\0'){
        printf("%c",questions[index]);
        fprintf(journal_file,"%c",questions[index]);
        index++;
    }
    index++;
    printf("\n");
    fprintf(journal_file,"\n");
}

int count_questions(){
    int index=0;
    int count=1;
    while(questions[index]!='\0'){
        if (questions[index]=='|'){
            count++;
        }
        index++;
    }
    return count;
}

void answer_question(FILE *journal_file){
    fgets(buffer,SIZE,stdin);
    // fscanf(stdin,"%s",buffer);
    // printf("your answer is: %s\n",buffer);
    fprintf(journal_file,"your answer is: %s\n",buffer);
}

void store_time(FILE *journal_file){
    time_t time_value=time(NULL);
    char *time_str=ctime(&time_value);
    fprintf(journal_file,"Time: %s\n",time_str);
}

int main(int argc, char *argv[]) {
    clear_buffer();

    //how many question are there?
    int question_count=count_questions();
    // printf("There are %d questions.\n",question_count);
    FILE *journal_file=fopen("journal.log","a+");

    //store time
    store_time(journal_file);

    for(int i=0;i<question_count;i++){
        ask_question(journal_file);
        answer_question(journal_file);
    }

    fprintf(journal_file,"-------------------------------------------------\n");

    fclose(journal_file);

    return 0;
}