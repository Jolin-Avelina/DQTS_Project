#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <limits.h> 
#define NUMBER_OF_PROCESSES 6
// #define QUANTUM_MICROSEC_RR 100000 // Time slice in microseconds, equiv to 100ms
#define MAX_SIZE 1000
#define ROWS 100
#define COLS 100
#define MAX_ARRAY_VAL 10000

bool isPrime(int n);
bool isValid(int x, int y, int n, int m);

void process1();
int lucas(long int n);
void process2();
void process3();
void process4();
void process5();
void process6();

// array of start and end times
// int startTimes[NUMBER_OF_PROCESSES];
// int arrivalTimes[NUMBER_OF_PROCESSES];
// int burstTimes[NUMBER_OF_PROCESSES];
// int endTimes[NUMBER_OF_PROCESSES];
// int tatTimes[NUMBER_OF_PROCESSES]; // turnaround times
// int wtTimes[NUMBER_OF_PROCESSES];  // waitTimes

// Things to do: wait time has to be calculated manually
// wait time added to
//  you know what, what if i just make a struct for this? Just to store timings.

struct processTime
{
    int id;
    // long double startTime;
    // long double endTime;

    long double tatTime;
    long double wtTime;
    bool finished;
    int chunks; //chunks is the number of quantums experienced by the process
    pid_t pids;

    struct timespec resumeTimes[MAX_ARRAY_VAL];
    struct timespec pauseTimes[MAX_ARRAY_VAL];
    long double burstTime;

    struct timespec endTime2;
    struct timespec startTime2;

    int pauseTimeCounter;
    int resumeTimeCounter;
    char processBound[50];
};

void processPrint()
{
    printf("Pi\tType\tBT/ms");

    printf("P1\tCPU\t");
}

void deleteFileifExists(char *file)
{
    // const char *file = "startendtimes.dat";
    // printf("%s\n", file);
    if (access(file, F_OK) == 0)
    {
        // file exists
        printf("[File Handler] %s exists!\n",file);
        // then delete it
        if (remove(file) == 0)
        {
            printf("[File Handler] %s deleted successfully.\n",file);
        }
        else
        {
            printf("[File Handler] Error: Unable to delete %s.\n",file);
        }
    }
    else
    {
        // file doesn't exist
        printf("[File Handler] %s does not exist! Creating now!\n",file);
    }
}

void child_task(int id, int chunks, struct processTime t)
{
    //  child_task(i, Processes[i].workloads, Processes[i]);

    // pause until scheduler gives it a turn
    // clock_t stopTime = clock();

    //https://man7.org/linux/man-pages/man3/raise.3.html
    // raise(SIGSTOP);
    printf("\t[Child %d] Raise SIGSTOP %d with result %d\n",id+1,SIGSTOP,raise(SIGSTOP));
    //returns 0 on success, and nonzero for failure, send this signal to self
    struct timespec end_time;

    switch (id)
    {
    case 0:
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        process1();
        //CPU Bound process, short
        break;
    case 1:
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        process2();
        //CPU Bound process, longest by far
        break;
    case 2:
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        process3();
        //IO Bound process, short
        break;
    case 3:
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        process4();
        //IO Bound process, longer
        break;
    case 4:
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        process5();
        //Mixed, IO Bound dominant process
        break;
    case 5:
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        process6();
        //Mixed, CPU Bound dominant process
        //this one turned out to be really fast
        break;
    default:
        printf("Default case is Matched.");
        break;
    }
    clock_gettime(CLOCK_MONOTONIC, &end_time);
    FILE *fp;
    fp = fopen("endtimesIN.dat", "a");
    fprintf(fp,"Current end time for %d %ld.%.9ld\n",id+1,end_time.tv_sec,end_time.tv_nsec);
    fclose(fp);

    // return t;
    exit(0);
}

int main()
{
    struct timespec start_time_Main,end_time_Main,start_time, end_time, wait_time;

    //starts timer
    clock_gettime(CLOCK_MONOTONIC, &start_time_Main);
    // printf("%ld.%.9ld\n", start_time_Main.tv_sec,start_time_Main.tv_nsec);

    //stores previous quantum length. 100000 microseconds=100ms
    long long int quantum_microsec_var = 100000;
    
    //stores previous quantum length. 100000 microseconds=100ms
    long long int quantum_microsec_var_prev = 100000;
    const char *CPUbound="CPU-Bound";
    const char *IObound="IO-Bound";

    //process metadata store here, not the actual processes.
    struct processTime Processes[NUMBER_OF_PROCESSES];

    //initialize everything
    for (int i = 0; i < NUMBER_OF_PROCESSES; i++)
    {
        Processes[i].finished = false;
        Processes[i].chunks = 0;
        Processes[i].id = i + 1;
        // Processes[i].startTime = 0;
        // Processes[i].burstTime = 0;
        Processes[i].burstTime = 0;
        // Processes[i].resumeTimeCounter=0;
        // Processes[i].pauseTimeCounter=0;
        Processes[i].resumeTimeCounter=0;
        Processes[i].pauseTimeCounter=0;
        if(i==0||i==1||i==5){
            //printf CPU bound
            strcpy(Processes[i].processBound,CPUbound);
        }else{
            //printf IO  bound
            strcpy(Processes[i].processBound,IObound);
        }

    }

    // check first if dat files exists, delete if yes
    deleteFileifExists("starttimes.dat");
    deleteFileifExists("endtimesIN.dat");
    // deleteFileifExists("endtimesOUT.dat");
    // deleteFileifExists("waitTimes.dat");
    // deleteFileifExists("pauseTimes.dat");
    // deleteFileifExists("resumeTimes.dat");

    int remaining = NUMBER_OF_PROCESSES;

    printf("[Scheduler] Booting up %d processes \n", NUMBER_OF_PROCESSES);

    // spawn children that react differently using switch
    // how do i calculate burst time

    for (int i = 0; i < NUMBER_OF_PROCESSES; i++)
    {
        pid_t pid = fork();
        if (pid < 0)
        { // fork failed
            perror("fork failed");
            exit(1);
        }
        else if (pid == 0)
        { // is a child
            clock_gettime(CLOCK_MONOTONIC, &start_time);

            FILE *fp;
            fp = fopen("starttimes.dat", "a");
            fprintf(fp,"Current start time for %d %ld.%.9ld\n",i+1,start_time.tv_sec,start_time.tv_nsec);
            fclose(fp);

            child_task(i, Processes[i].chunks, Processes[i]);

        }
        else
        { // is a parent
            // Parent (Scheduler) stores child PID
            // wait until child hits raise(SIGSTOP) so it's ready
            Processes[i].pids = pid;
            int status;
            waitpid(pid, &status, WUNTRACED);
            printf("[Scheduler] Starting Child %d (PID %d) with status %d\n",i+1,pid,status);
        }
    }

    int current = 0;
    while (remaining > 0)
    {
        if (Processes[current].finished==false)
        {
            //send a command to command line
            //https://www.geeksforgeeks.org/c/snprintf-c-library/
            char command[50];

            //https://man7.org/linux/man-pages/man3/snprintf.3.html, print to this string instead of stream.

            snprintf(command, 50, "ps -p %d -o %%cpu=", Processes[current].pids);
            //https://man7.org/linux/man-pages/man1/ps.1.html
            // ps function: report a snapshot of the current processes.
            //-p Select by PID.  This selects the processes whose process ID numbers appear in pidlist.  Identical to p and --pid.
            //%d put a PID in there
            //-o User-defined format.
            //%%cpu= cpu utilization of the process in "##.#" format (middle of page). %% so it is not confused with variable
            //  system(command);

            FILE *attempt;
            //https://man7.org/linux/man-pages/man3/popen.3.html
            //popen: pipe stream to or from a process
            //open a read-stream into file attempt
            attempt = popen(command, "r");

            // Read the output line by line
            double CPUtest;
            fscanf(attempt, "%lf", &CPUtest);
            printf("[Scheduler] CPU: %.1lf%% ", CPUtest);
            pclose(attempt);

            //set previous quantum_microsec_var
            quantum_microsec_var_prev = quantum_microsec_var;
                
            printf(" Quantum Adjust: %.2f ms,", (float)(quantum_microsec_var - quantum_microsec_var_prev)/1000);
            printf(" Previous: %.2f Current: %.2f ms\n", ((float)quantum_microsec_var_prev/1000), ((float)quantum_microsec_var/1000));

            // CPU usage < 40%, increase quantum by 20% (this is low CPU utilization)
            // CPU usage between 40-80%, this is acceptable and the quantum remains the same
            // CPU usage > 80%, decrease the quantum by 20% because the CPU utilization is high

            // Resume the process
            //https://www.geeksforgeeks.org/linux-unix/kill-command-in-linux-with-examples/
            // kill(Processes[current].pids, SIGCONT);
            printf("[Scheduler] Resuming Child %d (PID %d) by sending kill signal SIGCONT = %d to %d with result %d\n",current+1,Processes[current].pids,SIGCONT,Processes[current].pids,kill(Processes[current].pids, SIGCONT));
            //send this signal to the current process, twins with SIGSTOP


            clock_gettime(CLOCK_MONOTONIC, &wait_time);
            // Processes[current].timestampLast=wait_time;
            //add to resumeTimes and increment counter
            Processes[current].resumeTimes[Processes[current].resumeTimeCounter]=wait_time;
            Processes[current].resumeTimeCounter++;


            Processes[current].chunks += 1;
            // printf("Current time %d\n",(int)clock());

            // printf("[Scheduler] Resuming %s Child %d (PID %d)\n", Processes[current].processBound,Processes[current].id, Processes[current].pids);
            printf("\t[Child %d] is working... (PID %d)\n", Processes[current].id, Processes[current].pids);
            // printf("Current time 2 %d\n", (int)clock());

            // Let it run for the time quantum
            usleep(quantum_microsec_var);
            // like sleep but in microseconds, 100 milliseconds=this many microseconds.

            // check if the process finished during its quantum
            int status;

            //https://man7.org/linux/man-pages/man2/waitid.2.html
            // result is the exit status also
            int result=waitpid(Processes[current].pids, &status, WNOHANG);
            // printf("[Scheduler] Sending signal WNOHANG = %d to check if Child %d (PID %d) exited, with result %d\n",WNOHANG,current+1,Processes[current].pids,result);
            printf("[Scheduler] Check if %s Child %d (PID %d) exited with WNOHANG = %d with result %d\n",Processes[current].processBound,current+1,Processes[current].pids,WNOHANG,result);
            //suspend for a while and check if any of the children exited
            //WNOHANG return immediately if no child has exited.

            //https://man7.org/linux/man-pages/man3/wait.3p.html#RETURN_VALUE
            if (result == 0)
            {
                // still running, pause it
                // send a stop signal
                //Add burst time
                printf("\t[Child %d] Still running!\n",current+1);
                Processes[current].burstTime+=quantum_microsec_var;
                do
                {   //  keep trying to stop the process until it works
                    //https://man7.org/linux/man-pages/man2/kill.2.html
                    // kill(Processes[current].pids, SIGSTOP);
                    printf("[Scheduler] Stopping %s Child %d (PID %d) with SIGSTOP = %d to  with result %d\n",Processes[current].processBound,current+1,Processes[current].pids,SIGSTOP,kill(Processes[current].pids, SIGSTOP));

                    // check if it has successfully stopped to prevent zombie process
                    waitpid(Processes[current].pids, &status, WUNTRACED); // Confirm it stopped
                    // printf("[Scheduler] Sending signal WUNTRACED = %d to check if Child %d (PID %d) exited with result %d\n",WUNTRACED,current+1,Processes[current].pids,status);
                    printf("[Scheduler] Check if %s Child %d (PID %d) stopped with signal WUNTRACED = %d with result %d\n",Processes[current].processBound,current+1,Processes[current].pids,WUNTRACED,status);
                } while (!WIFSTOPPED(status));
                


                // printf("%d status\n",status);
                if (WIFSTOPPED(status))//returns true if the child process was stopped by delivery of a signal
                { // if no errors
                    // store to say that it is waiting
                    clock_gettime(CLOCK_MONOTONIC, &wait_time);
                    Processes[current].pauseTimes[Processes[current].pauseTimeCounter]=wait_time;
                    Processes[current].pauseTimeCounter++;

                    //print clock time
                    printf("[Scheduler] Stopped %s Child %d (PID %d) with total burst time of around %d milliseconds!\n",Processes[current].processBound,current+1, Processes[current].pids,(int)Processes[current].burstTime/1000);
                }
            }
            else if (result > 0)//exited
            {
                //add final burst
                Processes[current].burstTime+=quantum_microsec_var;

                //print statement
                printf("\t[Child %d] is done with total burst time of under %d milliseconds!\n",current+1,(int)Processes[current].burstTime/1000);

                //store
                // FILE *fp;
                // fp = fopen("endtimesOUT.dat", "a");
                // fprintf(fp,"Current end time for %d %ld.%.9ld\n",current+1,end_time.tv_sec,end_time.tv_nsec);
                // fclose(fp);

                //set as true
                Processes[current].finished = true;

                //decrement remaining
                remaining--;
            }
        }

        // move to next process in circular order, use mod
        current=(current+1)%NUMBER_OF_PROCESSES;
    }

    clock_gettime(CLOCK_MONOTONIC, &end_time_Main);
    printf("\nAll processes completed!\n");
    //read from start and end files
        //read from start file
    FILE *fp;
    int j,k;
    long double startTimej,endTimej,waitTimej;
    time_t endTimej2sec;
    long endTimej2n_sec;
    time_t startTimej2sec;
    long startTimej2n_sec;

    fp=fopen("starttimes.dat","r");
    while(fscanf(fp,"Current start time for %d %ld.%ld\n",&j,&startTimej2sec,&startTimej2n_sec)!=EOF){
        // printf("%d %.9Lf\n",j,startTimej);
        struct timespec startTimej2;
        startTimej2.tv_sec=startTimej2sec;
        startTimej2.tv_nsec=startTimej2n_sec;
        Processes[j-1].startTime2=startTimej2;
    }
    fclose(fp);
    // printf("Done with start times!\n");

    fp=fopen("endtimesIN.dat","r");
    while(fscanf(fp,"Current end time for %d %ld.%ld\n",&j,&endTimej2sec,&endTimej2n_sec)!=EOF){
        // printf("%d %.9Lf\n",j-1,endTimej); 
        struct timespec endTimej2;
        endTimej2.tv_sec=endTimej2sec;
        endTimej2.tv_nsec=endTimej2n_sec;
        Processes[j-1].endTime2=endTimej2;
    }
    fclose(fp);
    // printf("Done with end times!\n");
    // for(int i=0;i<NUMBER_OF_PROCESSES;i++){
    //     printf("%d\n",Processes[i].pauseTimeCounter);
    // }

    // set completion time as pause time end
    for(int i=0;i<NUMBER_OF_PROCESSES;i++){
        // printf("%d %d %.9Lf\n",i,Processes[i].pauseTimeCounter,Processes[i].endTime);
        // Processes[i].pauseTimes[Processes[i].pauseTimeCounter]=Processes[i].endTime;
        Processes[i].pauseTimes[Processes[i].pauseTimeCounter]=Processes[i].endTime2;
    }

    for(int i=0;i<NUMBER_OF_PROCESSES;i++){
        Processes[i].burstTime=0;
        for(int j=0;j<Processes[i].resumeTimeCounter;j++){
            Processes[i].burstTime+=(Processes[i].pauseTimes[j].tv_sec-Processes[i].resumeTimes[j].tv_sec)+(Processes[i].pauseTimes[j].tv_nsec-Processes[i].resumeTimes[j].tv_nsec)/1e9;
        }
        // Processes[i].burstTime=Processes[i].burstTime;
        // printf("%d %.9Lf\n",i+1,Processes[i].burstTime);
    }
    printf("ID\tQTnum\tAT(ms)\tBT(ms)\tCT(ms)\tTAT(ms)\tWT(ms)\n");

    for(int i=0;i<NUMBER_OF_PROCESSES;i++){
        printf("%d\t",i+1);
        printf("%d\t",Processes[i].chunks);
        // printf("%ld.%.9ld\t",start_time_Main.tv_sec,start_time_Main.tv_nsec);
        // printf("%ld.%.9ld\t",Processes[i].startTime2.tv_sec,Processes[i].startTime2.tv_nsec);

        long double startTimei=(Processes[i].startTime2.tv_sec-start_time_Main.tv_sec)+(Processes[i].startTime2.tv_nsec-start_time_Main.tv_nsec)/1e9;
        printf("%.2Lf\t",startTimei*1000);
        // printf("%ld.%.9ld\t",Processes[i].resumeTimes[0].tv_sec,Processes[i].resumeTimes[0].tv_nsec);
        // printf("%ld.%.9ld\t",Processes[i].endTime2.tv_sec,Processes[i].endTime2.tv_nsec);

        printf("%.2Lf\t",Processes[i].burstTime*1000);
        long double endTimei=(Processes[i].endTime2.tv_sec-Processes[i].startTime2.tv_sec)+(Processes[i].endTime2.tv_nsec-Processes[i].startTime2.tv_nsec)/1e9;
        printf("%.2Lf\t",endTimei*1000);
        
        Processes[i].tatTime=endTimei-startTimei;
        Processes[i].wtTime=endTimei-startTimei-Processes[i].burstTime;
        printf("%.2Lf\t",Processes[i].tatTime*1000);
        printf("%.2Lf\t",Processes[i].wtTime*1000);

        printf("\n");
    }
    
    long double totalBT,totalTAT,totalWT,tot,avgBT,avgTAT,avgWT=0;
    for(int i=0;i<NUMBER_OF_PROCESSES;i++){
        totalBT+=Processes[i].burstTime;
        totalWT+=Processes[i].wtTime;
        totalTAT+=Processes[i].tatTime;
    }
    printf("\nTotal(ms)\tAvg(ms)\n");
    printf("BT: %.2Lf\t%.2Lf\n",totalBT*1000,totalBT*1000/6);
    printf("TAT: %.2Lf\t%.2Lf\n",totalTAT*1000,totalTAT*1000/6);
    printf("WT: %.2Lf\t%.2Lf\n",totalWT*1000,totalWT*1000/6);

    //     //read from end file


    double elapsed = (end_time_Main.tv_sec - start_time_Main.tv_sec) + (end_time_Main.tv_nsec - start_time_Main.tv_nsec) / 1e9;
    printf("Total process time for %.6f seconds.\n", elapsed);


    return 0;
}

