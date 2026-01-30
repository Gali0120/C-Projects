/*
Gali Makias
12/12/2025
Project 3
Purpose: The purpose of this program is to create a library system that sorts different membership types, book genres, days borrowed, and different dicounts and policies
based on inputs from the user. The program will calculate every part of the transaction and display it.
*/


#include <stdio.h>
#define DAMAGE_FEE_THRESHOLD 3          //library policy definitions
#define DAMAGE_FEE 2
#define FREE_CHECKOUT_THRESHOLD 10
#define PROCESSING_FEE 1
const int STUDENT_MEM = 1;              //constant values for membership types
const int FACULTY_MEM = 2;
const int PUBLIC_MEM = 3;
const int PREMIUM_MEM = 4;
const int FICTION = 1;                  //constant values for book type
const int NON_FICTION = 2;
const int REFERENCE = 3;
const int CHILDREN = 4;
float calculateDamageFee(int bnum);                         //prototypes for all the functions.
float calculateDiscount(float subtotal, float discount);
void printMembershipType(int memberType);
int getMembershipType();
void displayMembershipInfo(int memberType);
int getMaxBooks(int memberType);
int getCheckoutPeriod(int memberType);
float getMemberDiscount(int memberType);
float getBookFee(int category);
float calculateLateFee(int daysLate);
float calculateSubtotal(const float bookFees[], int numBooks);
float applyDiscount(float subtotal, float discountRate);
float calculateFinalTotal(float subtotal, float discount, float lateFees, float processingFee, float damageFee);


int main() {
    int mem, cat = 0, bnum, mbook, days;                        //defining *some* of the variables used in the main function
    float numBooksInp = 0, maxDaysInput = 0, bookInput = 0;     //defining the inputs for future user prompts
    mem = getMembershipType();                          
    displayMembershipInfo(mem);
    mbook = getMaxBooks(mem);
    while(numBooksInp ==0){
        printf("Enter number of books to checkout:\n");
        scanf("%f", &numBooksInp);
        bnum = numBooksInp;                                 
        if(bnum<1){
            printf("You cant checkout negative books. Please enter a positive integer\n");
            bnum = 0;
            numBooksInp = 0;
        }
        else if(bnum > mbook){
            printf("Your membership type does not allow that number of books to be checked out. You are allowed a maximum of %d books\n", mbook);
            bnum = 0;
            numBooksInp = 0;
        }
        else if(bnum != numBooksInp){       //checking for in the input is an integer
            printf("That is not a valid number of books. Please enter a positive integer\n");
            bnum = 0;
            numBooksInp = 0;
        }
    }
    int catArr[bnum], timeArr[bnum];        //defining arrays to store category and time borrowed for each book
    
    int maxDays = getCheckoutPeriod(mem);
    for(int n=0; n<bnum; n++){              //for loop to assign category and time borrowed for each array position
        maxDaysInput = 0;
        bookInput = 0;
        printf(" --- Book %d --- \n", n+1);
        while(maxDaysInput==0){
            printf("Enter book category (1 - Fiction, 2 - Non-Fiction, 3 - Reference, 4 - Children): \n");
            scanf("%f", &maxDaysInput);
            cat = maxDaysInput;
            if(cat < 1 ){
                printf("That is not a valid input. Please enter an integer between or including 1 and 4\n");
                maxDaysInput = 0;
                cat = 0;
            }
            else if (cat != maxDaysInput){
                printf("That is not a valid input. Please enter an integer between or including 1 and 4\n");
                maxDaysInput = 0;
                cat = 0;
            }
            else if (cat > 4){
                printf("That is not a valid input. Please enter an integer between or including 1 and 4\n");
                maxDaysInput = 0;
                cat = 0;
            }
            else if (cat == maxDaysInput){
                cat = cat;
                catArr[n]=cat;

            }
        }
        while(bookInput==0){
            printf("Enter days book will be borrowed (Max days = %d):\n", maxDays);
            scanf("%f", &bookInput);
            days = bookInput;
            if(days < 0){
                printf("Days can not be negative, please enter a valid integer\n");
                bookInput = 0;
                days = 0;
            }
            else if (days != bookInput){
                printf("That is not a valid number of days. Please enter a positive integer:\n");
                bookInput = 0;
                days = 0;
            }
            else if (days == bookInput){
                timeArr[n]=days;
            }
        }
    }
    float dmgFee = 0;
    if (bnum>DAMAGE_FEE_THRESHOLD){
        dmgFee = calculateDamageFee(bnum);
    }
    printf("=== CHECKOUT SUMMARY ===\nMembership:");        //start of the checkout summary
    printMembershipType(mem);
    printf("\nNumber of books: %d\n", bnum);
    printf("Book Charges:\n");
    float bookFeeArr[bnum];
    for (int n=0; n<bnum; n++){                             //for loop to print info for each book
        printf("Book %d: ", n+1);
        switch(catArr[n]){
            case FICTION: printf("(Fiction):");
            break;
            case NON_FICTION: printf("(Non-Fiction):");
            break;
            case REFERENCE: printf("(Reference):");
            break;
            case CHILDREN: printf("(Children):");
            break;
        }
        float bookFee=getBookFee(catArr[n]);

        printf("$%.2f\n", bookFee);
        bookFeeArr[n]=bookFee;
    }
    float subtotal = calculateSubtotal(bookFeeArr, bnum);           //printing more info using functions below
    printf("Subtotal: $%.2f\n", subtotal);
    float discount = getMemberDiscount(mem);
    printMembershipType(mem); 
    float discamt = calculateDiscount(subtotal, discount);   
    printf(" discount (%.0f%%): -$%.2f\n", discount*100, discamt);
    printf("------------------------------------------\n");
    float afterDiscount = subtotal - discamt;
    printf("After discount: $%.2f\n", afterDiscount);
    int showLateFees = 0;
    for(int n=0; n<bnum; n++){                                      //for loop to check if there are any late books
        if(timeArr[n]>maxDays){
            showLateFees = 1;
        }
        
    }
    if (showLateFees == 1){
        printf("Late fees: \n");
    }
    int dlate, numLateBooks=0;
    float lateFees=0;
    for(int n = 0; n<bnum; n++){                                    //for loop to count number of late days and total late fee
        if (timeArr[n]>maxDays){
            dlate = timeArr[n]-maxDays;
            numLateBooks=numLateBooks+1;
            lateFees = lateFees + calculateLateFee(dlate);
            printf("Book %d: (%d days late): $%.2f\n", n+1, dlate, calculateLateFee(dlate));
        }
    }

    printf("---------------------------------------\n");            //more checkout summary information being calculated and printed
    printf("Total late fees: %.2f\n", lateFees);
    printf("Processing Fee: $%d\n", PROCESSING_FEE);
    printf("---------------------------------------\n");
    if (bnum>DAMAGE_FEE_THRESHOLD){
        printf("Damage fee: %.2f\n", dmgFee);
        printf("---------------------------------------\n");
    }
    float finalTotal=0;
    finalTotal = calculateFinalTotal(subtotal, discount, lateFees, PROCESSING_FEE, dmgFee);
    if (finalTotal-PROCESSING_FEE <FREE_CHECKOUT_THRESHOLD){
        finalTotal = finalTotal-PROCESSING_FEE;
        printf("Since your total was below $10, the proccessing fee for late books was waived.\n");
    }
    printf("TOTAL AMOUNT DUE: $%.2f\n", finalTotal);
    printf("Thank you for using the library!");

    
    return 0;
}

float calculateDamageFee(int bnum){         //function to calculate damage fee
    int numBooksDamaged=-1;
    float dmgInput=-1;
    while(dmgInput==-1){
        printf("Are any books damaged? If so, how many? (Type 0 for none)\n");
        scanf("%f", &dmgInput);
        numBooksDamaged = dmgInput;
        if(numBooksDamaged<0){
            printf("That is not a valid input. please enter 0 or a positive integer\n");
            numBooksDamaged=-1;
            dmgInput=-1;
        }
        else if (numBooksDamaged != dmgInput){
            printf("That is not a valid input. please enter 0 or a positive integer\n");
            numBooksDamaged=-1;
            dmgInput=-1;
        }
        else if (numBooksDamaged > bnum){
            printf("You cant damage more books than you checked out. please enter 0 or a positive integer\n");
            numBooksDamaged=-1;
            dmgInput=-1;
        }
    }
    float dmgFee = 0;
    if(numBooksDamaged > DAMAGE_FEE_THRESHOLD){
        dmgFee = DAMAGE_FEE;
    }
    return dmgFee;
}

float calculateDiscount(float subtotal, float discount){        //function to calculate discount based on membership type
    float discamt = subtotal*discount;
    return discamt;
}

void printMembershipType(int memberType){                       //function to print membership type
    switch(memberType){
        case STUDENT_MEM: printf(" Student");
        break;
        case FACULTY_MEM: printf(" Faculty");
        break;
        case PUBLIC_MEM: printf(" Public");
        break;
        case PREMIUM_MEM: printf(" Premium");
        break;
    }
}

int getMembershipType(){            //function to prompt the user to input membership type
    int mem, n;
    float inp = 0;
    while (inp==0){
        printf("What membership type do you have? \n1-student\n2-faculty\n3-public\n4-premium\n");
        scanf("%f", &inp);
        n = inp;        //changing float(inp) into an int(n)
        if (n == inp){  //checking if the input was an integer or not
            mem = inp;
            switch (mem){ //switch function 
                case STUDENT_MEM: mem = 1;
                break;
                case FACULTY_MEM: mem = 2;
                break;
                case PUBLIC_MEM: mem = 3;
                break;
                case PREMIUM_MEM: mem = 4;
                break;
                default: printf("That is not a valid membership. Please enter an integer including or between 1 and 4\n"); //default to check if input was negative
                mem = 0;
                inp = 0;
                break;
            }
        }
        else { //else statement for if the input is not an integer
            printf("That is not a membership type. Please enter an integer including or between 1 and 4\n");
            mem = 0;
            inp = 0;
        }
    }
    return mem;
}

void displayMembershipInfo(int memberType){             //function to display membership info
    switch (memberType){
        case STUDENT_MEM: printf("Benifits: 10%% discount, up to 5 books, 14-day checkout period\n");
        break;
        case FACULTY_MEM: printf("Benifits: 20%% discount, up to 10 books, 21-day checkout period\n");
        break;
        case PUBLIC_MEM: printf("Benifits: 0%% discount, up to 3 books, 7-day checkout period\n");
        break;
        case PREMIUM_MEM: printf("Benifits: 25%% discount, up to 15 books, 30-day checkout period\n");
        break;
    }
}

int getMaxBooks(int memberType){                    //function to determine the maximum number of books the user can check-out based on their membership type
    int max;
    switch(memberType){
        case STUDENT_MEM: max = 5;
        break;
        case FACULTY_MEM: max = 10;
        break;
        case PUBLIC_MEM: max = 3;
        break;
        case PREMIUM_MEM: max = 15;
        break;
    }
    return max;
}

int getCheckoutPeriod(int memberType){              //function to determine how long the user can check-out their books based on their membership type
    int time;
    switch(memberType){
        case STUDENT_MEM: time = 14;
        break;
        case FACULTY_MEM: time = 21;
        break;
        case PUBLIC_MEM: time = 7;
        break;
        case PREMIUM_MEM: time = 30;
        break;
    }
    return time;
}

float getMemberDiscount(int memberType){            //function to determine users discount based on their membership type
    float disc;
    switch(memberType){
        case STUDENT_MEM: disc = .1;
        break;
        case FACULTY_MEM: disc = .2;
        break;
        case PUBLIC_MEM: disc = 0;
        break;
        case PREMIUM_MEM: disc = .25;
        break;
    }
    return disc;
}

float getBookFee(int category){                     //function to determine the price of each book type
    float fee;
    switch(category){
        case FICTION: fee = 2.5;
        break;
        case NON_FICTION: fee = 3;
        break;
        case REFERENCE: fee = 5;
        break;
        case CHILDREN: fee = 1.5;
        break;
    }
    return fee;
}

float calculateLateFee(int daysLate){               //function to calculate late fee based on if they were late on any books
    const float LATE_FEE_PER_DAY = 0.5f;
    const float MAX_LATE_FEE_PER_BOOK = 10.0f;
    float fee = 0.0f;
    if (daysLate > 0){
        fee = daysLate*LATE_FEE_PER_DAY;
        if(fee>MAX_LATE_FEE_PER_BOOK){
            fee=MAX_LATE_FEE_PER_BOOK;
        }
    }
    else{
        fee = 0;
    }
    return fee;
}

float calculateSubtotal(const float bookFees[], int numBooks){      //function to calculate the subtotal before policy and discount
    float cost = 0;     
    for(int n=0; n < numBooks; n++){
        cost = cost + bookFees[n];
    }
    return cost;
}

float applyDiscount(float subtotal, float discountRate){            //function to apply discount to subtotal
    float tot;
    tot = subtotal * discountRate;
    return tot;
}

float calculateFinalTotal(float subtotal, float discount, float lateFees, float processingFee, float damageFee){        //function to determine the final total
    float ftot;
    ftot = (subtotal - (subtotal * discount)) + lateFees + processingFee + damageFee;
    return ftot;
}