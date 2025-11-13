
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include "libft/libft.h"

// REMOVIDO: Variável global 'g_ack' (Bônus)
// REMOVIDO: Função server_signal_check (Bônus)
volatile sig_atomic_t	g_ack = 1;

void	server_signal_check(int signal)
{
	// Qualquer vez que recebemos o SIGUSR2 do servidor, destrava o cliente.
	if (signal == SIGUSR2)
		g_ack = 0;
}

void	send_pid(int server_pid)
{
	int	client_pid;
	int	bit_index;
	int	bit;

	bit = 0;
	client_pid = getpid();
	bit_index = 32;
	while (bit_index > 0)
	{
		bit_index--;
		bit = client_pid >> bit_index;
		
		if (bit %2 != 0)
			kill(server_pid, SIGUSR1);
		else
			kill(server_pid, SIGUSR2);
		
		// --- BLOCO CRÍTICO DE ESPERA DO BÔNUS ---
		while (g_ack)
			usleep(10); // Espera o SIGUSR2 do servidor
		g_ack = 1; // Reseta a trava para esperar o próximo bit
	}
}

void	send_signal(int pid, unsigned char character, int bit_index)
{
	unsigned char	bit;

	bit = 0;
	while (bit_index > 0)
	{
		bit_index--;
		bit = character >> bit_index;
		
		if (bit % 2 != 0)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		
		// --- BLOCO CRÍTICO DE ESPERA DO BÔNUS ---
		while (g_ack)
			usleep(10); // Espera o SIGUSR2 do servidor
		g_ack = 1; // Reseta a trava para esperar o próximo bit
	}
}

int main(int argc, char *argv[])
{
	int			server_pid;
	int			i;

	if (argc != 3)
	{
		ft_printf("Syntax: %s <PID> <Message>\n", argv[0]);
		return (1);
	}

	// ⭐️ CORREÇÃO CRÍTICA: Registra a função que destrava o cliente
	// Se o servidor envia SIGUSR2, chame 'server_signal_check'
	signal(SIGUSR2, server_signal_check); 

	server_pid = ft_atoi(argv[1]);
	
    // Seu código de envio...
	send_pid(server_pid);
	i = 0;
	while (argv[2][i] != '\0')
	{
		send_signal(server_pid, (unsigned char) argv[2][i], 8);
		i++;
	}
	// Envio do caractere nulo '\0'
	send_signal(server_pid, argv[2][i], 8);
	
    return (0);
}

