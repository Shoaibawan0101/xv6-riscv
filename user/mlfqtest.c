
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Test 1: Check normal nice value.
void
test_normal_nice(void)
{
    printf("\nTest 1: Normal nice value\n");

    if(setnice(0) == 0)
        printf("PASS: setnice(0)\n");
    else
        printf("FAIL: setnice(0)\n");
}

// Test 2: Check positive nice value.
void
test_positive_nice(void)
{
    printf("\nTest 2: Positive nice value\n");

    if(setnice(2) == 0)
        printf("PASS: setnice(2)\n");
    else
        printf("FAIL: setnice(2)\n");
}

// Test 3: Check negative nice value.
void
test_negative_nice(void)
{
    printf("\nTest 3: Negative nice value\n");

    if(setnice(-2) == 0)
        printf("PASS: setnice(-2)\n");
    else
        printf("FAIL: setnice(-2)\n");
}

// Test 4: Check invalid nice values.
void
test_invalid_nice(void)
{
    printf("\nTest 4: Invalid nice value\n");

    if(setnice(5) == -1)
        printf("PASS: Invalid positive value rejected\n");
    else
        printf("FAIL: Invalid positive value accepted\n");

    if(setnice(-5) == -1)
        printf("PASS: Invalid negative value rejected\n");
    else
        printf("FAIL: Invalid negative value accepted\n");
}

// Test 5: Check CPU scheduling using child processes.
void
test_process_scheduling(void)
{
    printf("\nTest 5: Process scheduling\n");

    int pid = fork();

    if(pid < 0) {
        printf("FAIL: fork\n");
        return;
    }

    if(pid == 0) {
        setnice(1);

        printf("Child process running\n");

        volatile int count;
        for(count = 0; count < 10000000; count++) {
            // CPU workload
        }

        printf("Child process finished\n");
        exit(0);
    }
    else {
        setnice(-1);

        printf("Parent process running\n");

        volatile int count;
        for(count = 0; count < 10000000; count++) {
            // CPU workload
        }

        wait(0);
        printf("Parent: child process completed\n");
    }
}

// Main function
int
main(void)
{
    printf("\n================================\n");
    printf("       MLFQ SCHEDULER TEST      \n");
    printf("================================\n");

    test_normal_nice();
    test_positive_nice();
    test_negative_nice();
    test_invalid_nice();
    test_process_scheduling();

    printf("\n================================\n");
    printf("       TESTING COMPLETED        \n");
    printf("================================\n");

    exit(0);
}
