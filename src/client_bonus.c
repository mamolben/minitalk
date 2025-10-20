#include "minitalk.h"

volatile sig_atomic_t ack_received = 0;

void ack_handler(int sig) //Señal de confirmación del servidor
{
    if (sig == SIGUSR1)
        ack_received = 1; // Confirmación recibida
}


void send_bit (int pid, char bit) //Enviar un bit al servidor
{
    if (bit == '1')
        kill(pid, SIGUSR1); // Enviar señal SIGUSR1 para bit 1  
    else
        kill(pid, SIGUSR2); // Enviar señal SIGUSR2 para bit 0
    usleep(1000); // Pequeña pausa para asegurar que el servidor procese la señal
}

void send_char(int pid, unsigned char c)
{
    int i = 7;

    while (i >= 0)
    {
        if ((c >> i) & 1)
            kill(pid, SIGUSR1);
        else
            kill(pid, SIGUSR2);
        usleep(100);
        i--;
    }

    // Esperar ACK del servidor
    ack_received = 0;
    while (!ack_received)
        pause();
}

void send_message(int pid, const char *msg)
{
    int i = 0;

    while (msg[i])
    {
        send_char(pid, msg[i]);
        i++;
    }
    send_char(pid, '\0'); // Enviar fin de mensaje
}



int main(int argc, char **argv)
{
    int server_pid;

    if (argc != 3) // Verificar número correcto de argumentos
    {
        ft_putstr("Usage: ./client <server_pid> <message>\n");
        return (1);
    }       
    server_pid = ft_atoi(argv[1]); // Convertir PID del servidor a entero
    if (server_pid <= 0) // Verificar que el PID sea válido
    {
        ft_putstr("Invalid server PID.\n");
        return (1);
    }
    signal(SIGUSR1, ack_handler); // Configurar el manejador para la señal de confirmación
    send_message(server_pid, argv[2]); // Enviar el mensaje al servidor
    return (0);
}
