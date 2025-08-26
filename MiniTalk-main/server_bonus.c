#include "minitalk_bonus.h"

t_server	g_server;

void	signal_handler(int signal, siginfo_t *info, void *context)
{
    static int	byte_count = 0;

    (void)context;
    g_server.client_pid = info->si_pid;
    
    if (signal == SIGUSR1)
        g_server.character = g_server.character << 1;
    else if (signal == SIGUSR2)
        g_server.character = (g_server.character << 1) | 1;
    
    g_server.bit_count++;
    
    // Her bit için acknowledgment
    kill(g_server.client_pid, SIGUSR1);
    
    if (g_server.bit_count == 8)
    {
        if (g_server.character == 0)
        {
            ft_putchar('\n');
            ft_putnbr(byte_count);
            ft_putstr(" bytes received\n");
            kill(g_server.client_pid, SIGUSR2);
            byte_count = 0;
        }
        else
        {
            ft_putchar(g_server.character);
            byte_count++;
        }
        g_server.character = 0;
        g_server.bit_count = 0;
    }
}

void	print_pid(void)
{
    pid_t	pid;

    pid = getpid();
    ft_putstr("Server PID: ");
    ft_putnbr(pid);
    ft_putstr("\nWaiting for messages...\n");
}

int	main(void)
{
    struct sigaction	sa;

    g_server.character = 0;
    g_server.bit_count = 0;
    g_server.client_pid = 0;
    print_pid();
    
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO;
    sa.sa_sigaction = signal_handler;
    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);
    
    while (1)
        pause();
    return (0);
}
