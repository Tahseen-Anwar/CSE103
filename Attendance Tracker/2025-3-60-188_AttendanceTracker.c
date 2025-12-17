#include <stdio.h>
#include <string.h>

#define std_limit 300 //used to define the maximum limit of students the program can store.
#define id_limit 15 //used to define the maximum limit of characters the students id number can have.

struct Std_info{//
char std_name[100];// "name_limit + 1" is used because there is a null character inside the string array.
char std_id[id_limit+1];// same logic as "name_limit"
int class_attended;
int total_class;
};
int count = 0;//To check how many students data have been stored. Declared as global so all the functions can access it.
struct Std_info s[std_limit];//Structure declared as global so all the functions can access it.
//All the functions that are needed for this program (function prototypes).
void showWelcomeMessage();
void showMenuOptions();
void showAllRecords();
void addStudent();
void searchByStudentID();
void showAverageAttendance();
void showTotalAttendedClasses();
void showGoodByeMessage();

//the main function which calls the welcome function and makes and infinite loop until user chooses to exit
int main(){
    int i;
    showWelcomeMessage();
    while(1){
        showMenuOptions();
        printf("\nEnter your choice: ");
        scanf("%d",&i);

//If-Else ladder used to check which function the user wants to use. And user can use functions infinitely
        if(i==1)
        showAllRecords();
    else if(i==2)
        addStudent();
    else if(i==3)
        searchByStudentID();
    else if(i==4)
        showAverageAttendance();
    else if(i==5)
        showTotalAttendedClasses();
    else if(i==6){
        showGoodByeMessage();//only choice 6 can terminate the loop
        break;}
    else
        printf("Invalid input. Please try again.\n");
    }
    return 0;

}
//shows the welcome message when the program runs.
void showWelcomeMessage(){
    printf("\t\tWelcome to The Student Attendance Tracker Program\n");
}
//Prints the Option Menu for the user to choose desired function from.
void showMenuOptions(){
    printf("\n1. Show all student attendance records\n");
    printf("2. Add a new student record\n");
    printf("3. Search attendance by student ID\n");
    printf("4. Show average attendance percentage\n");
    printf("5. Show the total number of attended classes\n");
    printf("6. Exit Program\n");
}
//Shows all the student recored store by far. If no record is stored then it display a message.
void showAllRecords(){
    if(count==0){
        printf("\n\tNo Student records stored yet!\n");
        return;}

    printf("\n\t\tAll Student Records\n");

    //This loop show the list of students whose records are stored inside the program.
    for(int i=0;i<count;i++){
        printf("\nStudent %d\n",i+1);
        printf("Name          : %s\n", s[i].std_name);
        printf("ID            : %s\n", s[i].std_id);
        printf("Attended Class: %d\n", s[i].class_attended);
        printf("Total Class   : %d\n", s[i].total_class);

    }

}
//This function is used to add students records to the program.
void addStudent(){
    if(count >= std_limit){
        printf("Student limit reached.\n");
        return;}
    printf("\nEnter student name: ");
    scanf(" %s",s[count].std_name);// Name .

    printf("Enter student ID: ");
    scanf("%15s",s[count].std_id);// ID number.

    printf("Number of Class Attended: ");
    scanf("%d",&s[count].class_attended);

    printf("Total Number of Classes Conducted: ");
    scanf("%d",&s[count].total_class);

    printf("\n\tRecord stored successfully!\n");

    count++;//the counter is initially set to 0 then it is incremented by one to verify that a students record has been stored

}
//This functions asks the user for an students ID number to search the students information stored in the program. If this is run before adding any record it will display a message.
void searchByStudentID(){
    if(count==0){
        printf("\nNo Student records stored yet!\n");
        return;
    }

    char temp[id_limit + 1];
    printf("\nEnter student ID to search: ");
    scanf(" %15s", temp);
    int found=0;//Used to check if the record is found or not.
    for(int i=0;i<count;i++){
    if(strcmp(s[i].std_id, temp) == 0){//strcmp= "String compare" compares the user inputed ID to the stored students IDs to find the students record
        found=1;//When the ID is found in the stored records it flags it.
        printf("\nStudent Name: %s\n", s[i].std_name);
        printf("ID: %s\n", s[i].std_id);
        printf("Class Attended: %d\n", s[i].class_attended);
        printf("Total Class Conducted: %d\n", s[i].total_class);
        break;//Used to break the loop if Student data is found and to prevent Duplicate ID prints.
        }

    }
    if(found==0)//When the ID is not found in the stored records the value never changes, and it is used to print a message.
        printf("\nRecord not found.\n");

}
//This functions finds the Average attendance of all the students whose records have been stored.
void showAverageAttendance(){
    if(count==0){
        printf("\nNo Student records stored yet.\n");
        return;
    }
    int valid=0;//'valid' verifies that if a students has 0 total classes his record is not used to find the average.
    float sum=0;
    for (int i = 0; i <count; i++) {
        if (s[i].total_class != 0) //The division takes place when the total classes conducted is not 0 to avoid undefined answer.
        {
            sum += ((float)s[i].class_attended / s[i].total_class) * 100;//(float) is used to make the division a floating point division.
            valid++;
        }
    }
    if(valid==0){
        printf("\nNo valid attendance data.\n");
        return;
    }

    float avg = sum / valid;//When there is 10 students with total class more than 0 and one with 0, the average is counted with 10 students not 11.

    printf("\n Average Attendance = %.2f%%\n", avg);//"%%" is used to show '%' in output
}



//This function adds the number of classes attended by all the students whose record have been stored in the program.
void showTotalAttendedClasses(){
    if(count==0){
        printf("\nNo Student records stored yet.\n");
        return;
    }
    int sum=0;
    for(int i=0;i<count;i++){
        sum+=s[i].class_attended;
    }
    printf("\nTotal classes attended by all students: %d\n", sum);
}
//This function shows the Farewell message.
void showGoodByeMessage(){
    printf("\n\t\tThank You for using this program\n");
}



