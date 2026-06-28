#include <stdio.h>
#include <string.h>
#define MAX_STUDENT 100
#define NAME_SIZE 50
int count = 0;
typedef struct {
    char name[NAME_SIZE];
    int age;
    int grade;
}Student;
void addStudent(Student *students){
    if(count == MAX_STUDENT){
        printf("KlassPerepolnen");
        return;
    }
    Student local;
    
    printf("Text name:");
    scanf("%s", local.name);
    printf("Text age: ");
    scanf("%d", &local.age);
    printf("Text grade: ");
    scanf("%d", &local.grade);
    students[count] = local;
    count ++;
}
void printAll(Student *students){
    if(count == 0){
        printf("But nobody came...");
        return;
    }
    
    for(int i = 0; i<count; i++){
        printf("%d. Name: %s, Age: %d, Grade: %d \n", i+1, students[i].name, students[i].age, students[i].grade);
    }
    
}
void findeByName(Student *students){
    char NF[NAME_SIZE];
    printf("enter name to find: ");
    scanf("%s", NF);
    for(int i = 0; i < count; i++){
        if(strcmp(students[i].name, NF) == 0){
            printf("%s is student with %d id", NF, i+1);
            return;
        }
    }
    printf("student don't finde:( may be your enter has worng?");
}
void ChangeStudentGrade(Student *students){
    int ID = 0;
    int NG = 0;
    printf("enter the student ID: ");
    scanf("%d",&ID );
    printf("enter gradge: ");
    scanf("%d", &NG);
    if(ID > count){
        printf("student don't find:(");
    }
    else{
        students[ID -1].grade = NG;
    }
}
void SaveToFile(Student *students, char *name){
    // fopen({Название файла - char[]}, {Тип открытия(w, r, x) - char[]})
    FILE *file = fopen(name, "w");
    if(file == NULL){
        printf("error to open");
        return;
    }
    // fprintf({Указатель на файл - FILE*}, "", a,b,c,)
    // "" и  a, b, c - также как в стандартном printf()



    fprintf(file, "%d\n", count);
    for(int i = 0; i < count; i++){
        fprintf(file, "%s %d %d \n", students[i].name, students[i].age, students[i].grade);
    }    
    fclose(file);
    return;
}

void LoadFromFile(Student *students, char *name){
    FILE *file = fopen(name, "r");
    if(file == NULL){
        printf("error to open:(");
        return;
    }
    int c;
    if(fscanf(file, "%d", &c) != 1){
        printf("ERROR TO READ FILE");
        fclose(file);
        return;
    };
    if(count + c > MAX_STUDENT){
        printf("too many student in file");
        fclose(file);
        return;
    }
    int caunt = count;
    for(int i = caunt; i < caunt +c; i++){
        if(fscanf(file, "%49s %d %d", students[i].name, &students[i].age, &students[i].grade) != 3){
            printf("error on %d string", i - count);
            fclose(file);
            return;
        }
        count++;
    }
    fclose(file);
    return;
}
void printMenu(){
    printf("===== Student Manager ===== \n1. Add student \n2. Show all students\n3. Find student by name\n4. Change student grade\n5. Save students to file \n6. Load students from file\n0. Exit\nChoose option:  ");
}
int main(){
    
    Student students[MAX_STUDENT];
    int option;
    char fileName[NAME_SIZE];
    while(1){
        printMenu();
        
        scanf("%d", &option);
        switch (option){
            case 1:
                addStudent(students);
                break;
            case 2:
                printAll(students);
                break;
            case 3:
                findeByName(students);
                break;
            case 4:
                printAll(students);
                ChangeStudentGrade(students);
                break;
            case 5:
                printf("Print name of file: ");
                scanf("%s", fileName); 
                SaveToFile(students, fileName);
                break; 
            case 6:
                printf("Print name of file: ");
                scanf("%s", fileName); 
                LoadFromFile(students, fileName);
                printAll(students);
                break; 
            default:
                printf("Unknow funkcia \n");
                break;
            }
            // scanf("%d",option );
    }
    printAll(students);
}
