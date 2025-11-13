
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include "libft/libft.h"

//We declare a global variable to store the Client PID we're going to build
	//each time we run the Client program.
static int	g_client_pid = 0;

int	handle_pid_bit(int signal)
{
	// ⭐️ CORREÇÃO: Declaração da variável estática, que estava faltando (causa do erro de compilação)
	static int	bit_index = 0; 
	
	// 1. Processa o bit recebido
	g_client_pid = g_client_pid << 1;
	if (signal == SIGUSR1) 
		g_client_pid = g_client_pid | 1;
	bit_index++;
	
    // ❌ IMPORTANTE: NENHUM kill() ou usleep() deve estar aqui para a Parte Obrigatória.

	// 2. Verifica se o PID está completo
	if (bit_index == 32)
	{
		bit_index = 0;
		return (1); // Retorna 1 para iniciar o recebimento da mensagem
	}
	return (0); // Retorna 0 para continuar recebendo o PID
}

int	handle_char_bit(int signal)
{
	static char	c = 0;
	static int	bit_index = 0;

	c = c << 1;
	if (signal == SIGUSR1)
		c = c | 1;
	bit_index++;
    
    // ❌ REMOVIDO: usleep() e kill() para o Bônus

	if (bit_index == 8)
	{
		bit_index = 0;
		if (c == '\0')
		{
			ft_printf("\n");
			g_client_pid = 0;
			return (1);
		}
		ft_printf("%c", c);
		c = 0;
	}
	return (0);
}

void	handle_signal(int signal)
{
	//Each time we receive a signal (1 or 0), the program sends it to handle_signal().
		//We declare two static variables to check each time we receive a signal if:
	static int	got_full_pid = 0; //We finished to build the Client PID.
	static int	got_full_message = 0; //We finished building and printing the message.

	//If we're still on the first 32 signals, still building the Client PID:
	if (!got_full_pid) //The program calls the handle_pid_bit function to build the Client PID.
		got_full_pid = handle_pid_bit(signal); //And the return tells it if we're finished or not.
	//If we're already done with the Client PID, we start working in the message.
	else //The program calls the handle_char_bit function to receive and print the message.
		got_full_message = handle_char_bit(signal); //And the return tells it if we're finished or not.
	//Only after we finish printing the message, we restart the value of the two
		//static variables, to prepare for a new client and message.
	if (got_full_message == 1)
	{
		got_full_pid = 0;
		got_full_message = 0;
		return ; //Then we return.
	}
}

int	main(void)
{
	//First we print the server PID to the terminal.
	ft_printf("Server Process ID: %d\n", getpid());
	//Then we prepare the program to receive the signals
	//(SIGUSR1 for 1 and SIGUSR2 for 0).
	signal(SIGUSR1, handle_signal);
	signal(SIGUSR2, handle_signal);
	//Then we create a loop to wait for signals with pause().
	while (1)
		pause();
	return (0);
}
