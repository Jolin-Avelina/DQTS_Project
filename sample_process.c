/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby,
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <string.h>

// https://www.kaggle.com/datasets/yasserh/wine-quality-dataset

bool isPrime(int n) // a helper function for process1
{
    // 0 and 1 are not prime numbers
    // https://www.geeksforgeeks.org/c/c-program-to-print-prime-numbers-from-1-to-n/
    if (n == 1 || n == 0)
        return false;

    // Check for divisibility from 2 to sqrt(n)
    for (int i = 2; i <= sqrt(n); i++)
    {
        if (n % i == 0)
            return false;
    }
    return true;
}

void process1()
{
    //     Longer CPU-bound task :-
    // Calculate large prime numbers without dp, brute force method
    // Brute force method, the most inefficient one
    // Max 32-bit int
    // int a = 2147483647;
    int N = 1000000;

    // Check every number from 1 to N
    for (int i = 1; i <= N; i++)
    {
        // if (isPrime(i)) {
        //     printf("%d ", i);
        // }
        isPrime(i);
    }

    // this takes around 10s to execute
}

int lucas(long int n)
{ // in process2

    // Base cases
    if (n == 0)
        return 2;
    if (n == 1)
        return 1;

    // recurrence relation
    return lucas(n - 1) + lucas(n - 2);
}

void process2()
{
    // https://www.geeksforgeeks.org/dsa/lucas-numbers/

    long int N = 43;
    lucas(N);

    // printf("%lld\n",lucas(N));
    // this takes around 5 seconds
}



void process3()
{
    //     Longer I/O-bound task :-
    // Read from large csv file, preferably some sort of dataset used for machine learning
    // Then write the stream to another file
    // takes ~10 seconds to execute
    char readPath[] = "C:/Users/asus/Desktop/operating system/DQTS_Project/process3read.csv";
    char writePath[] = "C:/Users/asus/Desktop/operating system/DQTS_Project/process3write.csv";

    // file to write to
    // if it exists, empty it
    FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process3write.csv", "w");
    fclose(fw);

    // file to be read from
    FILE *fp = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process3read.csv", "r");
    // Store the content of the file
    if (!fp)
    {
        printf("Can't open file!");
    }
    else
    {
        char buffer[1024];
        char title[1024];
        int row = 0;
        int column = 0;

        while (fgets(buffer, 2048, fp))
        {
            column = 0;
            row++;

            // To avoid printing of column
            // names in file can be changed
            // according to need
            // if (row == 1)continue;

            // Splitting the data
            char *value = strtok(buffer, ";");

            while (value)
            {
                // open another file, append value then close
                // first check if the file exists.
                FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process3write.csv", "a");
                fprintf(fw, "%s\n", value);
                fclose(fw);

                value = strtok(NULL, "; ");
                column++;
            }

            // printf("\n");
        }

        // Close the file
        fclose(fp);
    };
}
void process4()
{
    //     Longer I/O-bound task :-
    // Read from large csv file, preferably some sort of dataset used for machine learning
    // Then write the stream to another file
    // takes ~10 seconds to execute

    char readPath[] = "C:/Users/asus/Desktop/operating system/DQTS_Project/process4read.csv";
    char writePath[] = "C:/Users/asus/Desktop/operating system/DQTS_Project/process4write.csv";

    // file to write to
    // if it exists, empty it
    FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process4write.csv", "w");
    fclose(fw);

    // file to be read from
    FILE *fp = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process4read.csv", "r");
    // Store the content of the file
    if (!fp)
    {
        printf("Can't open file!");
    }
    else
    {
        char buffer[1024];
        char title[1024];
        int row = 0;
        int column = 0;

        while (fgets(buffer, 2048, fp))
        {
            column = 0;
            row++;

            // To avoid printing of column
            // names in file can be changed
            // according to need
            // if (row == 1)continue;

            // Splitting the data
            char *value = strtok(buffer, ";");

            while (value)
            {
                // open another file, append value then close
                // first check if the file exists.
                FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process4write.csv", "a");
                fprintf(fw, "%s\n", value);
                fclose(fw);

                value = strtok(NULL, "; ");
                column++;
            }

            // printf("\n");
        }

        // Close the file
        fclose(fp);
    };
}

void process5(){
    printf("%d",5);
}
void process6(){
    printf("%d",6);
}


int main()
{
    // https://www.geeksforgeeks.org/cpp/how-to-measure-time-taken-by-a-program-in-c/
    // printf("Hello World");
    clock_t t;
    t = clock();
    process4();
    t = clock() - t;
    double time_taken = ((double)t) / CLOCKS_PER_SEC; // in seconds

    printf("process2() took %f seconds to execute \n", time_taken);
    return 0;
}