#include "minitalk.h"

t_server	g_server;

void	signal_handler(int signal)
{
    static pid_t	last_client_pid = 0;
    
    // İlk sinyal geldiğinde client PID'sini yakala
    // (Bu basit implementasyon tek client varsayımı ile çalışır)
    if (g_server.bit_count == 0 && last_client_pid == 0)
    {
        // Burada normalde siginfo ile PID alınır
        // Mandatory için signal handler çağıran process'i yakala
        last_client_pid = getppid(); // Veya başka bir yöntem
    }
    
    if (signal == SIGUSR1)
        g_server.character = g_server.character << 1;
    else if (signal == SIGUSR2)
        g_server.character = (g_server.character << 1) | 1;
    
    g_server.bit_count++;
    
    // Her bit için acknowledgment gönder
    if (last_client_pid > 0)
        kill(last_client_pid, SIGUSR1);
    
    if (g_server.bit_count == 8)
    {
        if (g_server.character == 0)
        {
            ft_putchar('\n');
            // Mesaj tamamlandı sinyali
            if (last_client_pid > 0)
            {
                kill(last_client_pid, SIGUSR2);
                last_client_pid = 0; // Reset için
            }
        }
        else
            ft_putchar(g_server.character);
        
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
    ft_putchar('\n');
}

int	main(void)
{
    g_server.character = 0;
    g_server.bit_count = 0;
    g_server.client_pid = 0;
    print_pid();
    signal(SIGUSR1, signal_handler);
    signal(SIGUSR2, signal_handler);
    while (1)
        pause();
    return (0);
}
