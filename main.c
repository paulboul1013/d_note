#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100000
#define MAX_QUESTIONS 1000
#define MAX_QUESTION_LEN 512

char buffer[SIZE];
char questions[MAX_QUESTIONS][MAX_QUESTION_LEN];

void clear_buffer(){
    memset(buffer,0,SIZE);
}

int load_questions(const char *path){
    FILE *question_file = fopen(path, "r");
    if (question_file == NULL){
        return -1;
    }

    int count = 0;
    while (count < MAX_QUESTIONS && fgets(questions[count], MAX_QUESTION_LEN, question_file) != NULL){
        size_t len = strlen(questions[count]);
        while (len > 0 && (questions[count][len - 1] == '\n' || questions[count][len - 1] == '\r')){
            questions[count][len - 1] = '\0';
            len--;
        }

        if (len == 0){
            continue;
        }
        count++;
    }

    fclose(question_file);
    return count;
}

void ask_question(FILE *journal_file, const char *question){
    printf("%s\n", question);
    fprintf(journal_file, "%s\n", question);
    fprintf(journal_file,"\n");
}

void answer_question(FILE *journal_file){
    if (fgets(buffer,SIZE,stdin) == NULL){
        strcpy(buffer, "[no input]\n");
    }
    fprintf(journal_file,"your answer is: %s\n",buffer);
}

void store_time(FILE *journal_file){
    time_t time_value=time(NULL);
    char *time_str=ctime(&time_value);
    fprintf(journal_file,"Time: %s\n",time_str);
}

int main(int argc, char *argv[]) {
    clear_buffer();

    (void)argc;
    (void)argv;

    int question_count = load_questions("questions.txt");
    if (question_count <= 0){
        fprintf(stderr, "Failed to load questions from questions.txt\n");
        return 1;
    }

    FILE *journal_file=fopen("journal.log","a+");
    if (journal_file == NULL){
        fprintf(stderr, "Failed to open journal.log\n");
        return 1;
    }

    //store time
    store_time(journal_file);

    for(int i=0;i<question_count;i++){
        ask_question(journal_file, questions[i]);
        answer_question(journal_file);
    }

    fprintf(journal_file,"-------------------------------------------------\n");

    fclose(journal_file);

    return 0;
}
