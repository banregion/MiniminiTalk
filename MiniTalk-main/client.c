#include "minitalk.h"

t_client	g_client;

void	client_handler(int signal)
{
    if (signal == SIGUSR1)
        g_client.received_signal = 1;
    else if (signal == SIGUSR2)
    {
        ft_putstr("Message received successfully!\n");
        exit(0);
    }
}

void	send_bit(pid_t pid, int bit)
{
    g_client.received_signal = 0;
    
    if (bit == 0)
        kill(pid, SIGUSR1);
    else
        kill(pid, SIGUSR2);
    
    // Handshake bekleme - usleep olmadan
    while (!g_client.received_signal)
        pause();  // CPU efficient bekleme
}

void	send_char(pid_t pid, unsigned char c)
{
    int	bit_index;

    bit_index = 7;
    while (bit_index >= 0)
    {
        send_bit(pid, (c >> bit_index) & 1);
        bit_index--;
    }
}

void	send_string(pid_t pid, char *str)
{
    int	i;

    i = 0;
    while (str[i])
    {
        send_char(pid, str[i]);
        i++;
    }
    send_char(pid, 0);
}

int	validate_args(int argc, char **argv)
{
    if (argc != 3)
    {
        ft_putstr("Usage: ./client <server_pid> <message>\n");
        return (0);
    }
    if (ft_atoi(argv[1]) <= 0)
    {
        ft_putstr("Error: Invalid PID\n");
        return (0);
    }
    return (1);
}

int	main(int argc, char **argv)
{
    if (!validate_args(argc, argv))
        return (1);
    g_client.server_pid = ft_atoi(argv[1]);
    g_client.received_signal = 0;
    signal(SIGUSR1, client_handler);
    signal(SIGUSR2, client_handler);
    send_string(g_client.server_pid, argv[2]);
    ft_putstr("Message sent!\n");
    return (0);
}
