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
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// #include <sys/wait.h>

#define ROWS 50
#define COLS 50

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
        }
    };
    // Close the file
    fclose(fp);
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
    };
    // Close the file
    fclose(fp);
}

void process5()
{
    printf("%d", 5);
    // i/o-> cpu -> i/o
    // Read from large csv (longer than 4 but shorter than 3, calculate addition and then write results to a file

    FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process5write.csv", "w");
    fclose(fw);
    // check if file to write to exists, if yes, empty it then close it

    FILE *fr = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process5read.csv", "r");
    // check if file to read to exists, if yes, open it

    if (!fr)
    {
        printf("Can't open file!");
    }
    else
    {
        //
        char buffer[2048];
        int row = 0;
        int col = 0;

        // do ph to h+ conversion
        //[H⁺] = 10^(−pH)
        // open fw and write header
        FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process5write.csv", "w");
        fprintf(fw, "sulfurRatio;pH;hydrogen ion mols per ml\n");
        fclose(fw);

        while (fgets(buffer, 2048, fr))
        {
            /* code */
            col = 0;
            row++;
            char *pend;
            if (row == 1)
                continue;

            char *value = strtok(buffer, ";");
            while (value)
            {
                if (col == 6)
                {
                    float freeSulfur = strtof(value, NULL);
                    value = strtok(NULL, ";");
                    col++;
                    float totalSulfur = strtof(value, NULL);

                    // sulfur ratio is free/total sulfur
                    float sulfurRatio = freeSulfur / totalSulfur;

                    FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process5write.csv", "a");
                    fprintf(fw, "%.2f;", sulfurRatio);
                    fclose(fw);
                }

                if (col == 9)
                {
                    printf("pH:");
                    printf("%s\n", value);

                    // convert to double value
                    float pH = strtof(value, NULL);
                    float ion = pow(10, -pH) * 1000;

                    // printf("%.2f\n",pH*2);
                    FILE *fw = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process5write.csv", "a");
                    fprintf(fw, "%.2f;%.6f\n", pH, ion);
                    fclose(fw);
                    // convert this value to double
                }
                value = strtok(NULL, ";");
                col++;
            }
        }
        printf("\n");
    }
    fclose(fr);
}

bool isValid(int x, int y, int n, int m)
{
    return x >= 0 && x < n && y >= 0 && y < m;
}

void process6()
{
    // gold mine problem https://www.geeksforgeeks.org/dsa/gold-mine-problem/#alternate-approach-inplace-tabulation-from-left-to-right-topdown-dp
    // srand((unsigned int)time(NULL));
    // 2d matrix of 10*10 random numbers
    int min = 0;
    int max = 11;
    int arr[ROWS][COLS] = {0};

    // initializing 2d array
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            arr[i][j] = rand() % (max - min + 1) + min;
        }
        // printf("\n");
    }
    int m=COLS;
    int n=ROWS;

    for (int y = m - 2; y >= 0; y--)
    {
        for (int x = 0; x < n; x++)
        {
            int maxprev = 0;

            // move from right-upper
            if (isValid(x - 1, y + 1, n, m))
            {
                maxprev = fmax(maxprev, arr[x - 1][y + 1]);
            }
            // move from right cell
            if (isValid(x, y + 1, n, m))
            {
                maxprev = fmax(maxprev, arr[x][y + 1]);
            }
            // move from right-lower cell
            if (isValid(x + 1, y + 1, n, m))
            {
                maxprev = fmax(maxprev, arr[x + 1][y + 1]);
            }
            arr[x][y] += maxprev;
        }
    }
    // find the maximum in the first column
    int result = 0;
    for (int i = 0; i < n; i++)
    {
        result = fmax(result, arr[i][0]);
    }

    // printf("%d\n", maxGold(arr));
    // maxGold(arr);

    // open txt file and store it there
    FILE *fmatrix = fopen("C:/Users/asus/Desktop/operating system/DQTS_Project/process6write.txt", "w");
    fprintf(fmatrix, "The answer to this gold mine problem is %d\n", result);
    fclose(fmatrix);
}

int main()
{
    https://www.geeksforgeeks.org/cpp/how-to-measure-time-taken-by-a-program-in-c/
    printf("Hello World");
    clock_t t;
    t = clock();
    process6();
    t = clock() - t;
    double time_taken = ((double)t) / CLOCKS_PER_SEC; // in seconds

    printf("process2() took %f seconds to execute \n", time_taken);
    return 0;
    // pid_t pid;
    // printf("This is P1 (%d), child of PPID=%d\n",getpid(),getppid());

}