/*
Gali Makias
11/17/2025
Project 2
Purpose: The purpose of this project is to take valid inputs for department sections, number of criteria evaluations, and the scores for the evaluations. The code then takes
those values and calculates average, performance rating score, and bonus eligibility. The program uses functions to make a simpler main function.
*/
#include <stdio.h>
int getDepartment (){ //function to determine department category
    int dep, n;
    float inp = 0;
    while (inp==0){
        printf("What department are you in? \n1-sales\n2-engineering\n3-marketing\n4-Human Recources\n");
        scanf("%f", &inp);
        n = inp;        //changing float(inp) into an int(n)
        if (n == inp){  //checking if the input was an integer or not
            dep = inp;
            switch (dep){ //switch function 
                case 1: dep = 1;
                break;
                case 2: dep = 2;
                break;
                case 3: dep = 3;
                break;
                case 4: dep = 4;
                break;
                default: printf("That is not a valid department. Please enter an integer including or between 1 and 4\n"); //default to check if input was negative
                dep = 0;
                inp = 0;
                break;
            }
        }
        else { //else statement for in the input was not an integer
            printf("That is not a valid department. Please enter an integer between 1 and 4\n");
            dep = 0;
            inp = 0;
        }
    }
    return dep;
}
int getNumCriteria(){ //function to determie how many criteria are being evaluated. Same method of checking for integer used
    int num, n;
    float inp = 0;
    while (inp==0){
        printf("How many criteria would you like to evaluate? Enter a positive integer\n");
        scanf("%f", &inp);
        n = inp;
        if (n <=0){
            printf("That is not a valid entry. Enter a positive integer\n");
            inp = 0;
            num = 0;
        }
        else if (n==inp){
            num = inp;
        }
        else{
            printf("That is not a valid entry. Enter a positive integer\n");
            inp = 0;
            num = 0;
        }
    }
    return num;
}
float getScore(int criteriaNum){    //function to ask the use for their score on n evaluation
    float score, inp = -1;
    while (inp == -1){  //using -1 since 0 is a valid input for the score
        printf("What is your score for %d?(0-100)\n", criteriaNum);
        scanf("%f", &inp);
        if (inp<0){ //negative input invalid
            printf("That is not a valid score. Please eneter a number between 0 and 100.\n");
            inp = -1;
        }
        else if (inp>100){  //input greater than 100 invalid
            printf("That is not a valid score. Please eneter a number between 0 and 100.\n");
            inp = -1; 
        }
        else{
            score = inp;
        }
    }
    return score;
}
float calculateAverage(float total, int count){ //function to calculate the average scores inputted
    float avg = 0;
    avg = total/count;
    return avg;
}
void displayDepartment(int deptCode){   //function to display department
    switch(deptCode){
        case 1: printf("Sales\n");
        break;
        case 2: printf("Engineering\n");
        break;
        case 3: printf("Marketing\n");
        break;
        case 4: printf("Human Recources\n");
        break;
    }
}
int isBonusEligible(float average){ //function to determine if the user is eligible for a bonus based on the calculated average
    int ans;
    if(average >=70){
        ans = 1;
    }
    else{
        ans = 0;
    }
    return ans;
}
void displayPerformanceRating(float average){   //function to display the performance rating based on the calculated average
    if(average>=90){
        printf("Performance rating is outstanding.\n");
    }
    else if(average <90 && average >=80){
        printf("Performance rating exeeds expectations.\n");
    }
    else if(average <80 && average >=70){
        printf("Performance rating meets expectations.\n");
    }
    else if(average <70 && average >=60){
        printf("Performance rating needs improvement.\n");
    }
    else if(average <60){
        printf("Performance rating is unsatisfactory.\n");
    }
}
int main() {
    int dep, numc, n, m;    
    float tscore=0, avg;
    dep = getDepartment();  //calling function to prompt user to input department and assigning it to dep
    numc = getNumCriteria();    //calling function to prompt user to input total number of criteria and assigning it to numc
    for (n=1; n<=numc; n++){    //for loop to add all the total scores based on numc
        float tempscore = getScore(n);
        tscore = tscore + tempscore;
    }
    avg = calculateAverage(tscore, numc);   //calling function to calculate average and assigning it to avg
    printf("Your average performance score for ");  //output
    displayDepartment(dep); //calling function to display department name for user based on their input for getDepartment
    printf("is %f\n", avg); 
    m = isBonusEligible(avg);   //calling function to call for a 0 or 1 in order to determine bonus eligibility
    if (m==1){  // if statements to assign 0 and 1 to either eiligible or not eligible
        printf("You are eligible for a bonus!\n");
    }
    else if (m==0){
        printf("You are not eligible for a bonus\n");
    }
    displayPerformanceRating(avg);  //calling function to display average of all scores

    return 0;
}