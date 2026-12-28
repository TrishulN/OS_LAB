#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Signal Handler (user-space equivalent of an ISR)
void handle_sigint(int sig) {
    (void)sig; // Avoid unused parameter warning

    // write() is used because it is an async-signal-safe system call
    const char msg[] = "\n[Interrupt Caught!] Safely intercepting Ctrl+C (SIGINT).\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    
    const char exit_msg[] = "Exiting program cleanly.\n";
    write(STDOUT_FILENO, exit_msg, sizeof(exit_msg) - 1);
    
    _exit(0); // Async-signal-safe alternative to exit(0)
}

int main() {
    // Register custom handler for the SIGINT signal
    if (signal(SIGINT, handle_sigint) == SIG_ERR) {
        perror("Failed to register signal handler");
        return 1;
    }

    printf("Program running. Try pressing Ctrl+C to trigger a hardware/software interrupt...\n");

    // Infinite loop representing a continuous background task
    while (1) {
        printf("Processing background tasks... (Looping)\n");
        fflush(stdout); // Ensure output prints immediately before sleeping
        sleep(2);
    }

    return 0;
}

/*
OUTPUT:
~$ gcc interrupts_prog.c -o interrupts_prog && ./interrupts_prog
Program running. Try pressing Ctrl+C to trigger a hardware/software interrupt...
Processing background tasks... (Looping)
Processing background tasks... (Looping)
Processing background tasks... (Looping)
Processing background tasks... (Looping)
^C
[Interrupt Caught!] Safely intercepting Ctrl+C (SIGINT).
Exiting program cleanly.
*/
