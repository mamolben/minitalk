#include "minitalk.h"

void send_bit (int pid, char bit) //Enviar un bit al servidor
{
    if (bit == '1')
        kill(pid, SIGUSR1); // Enviar señal SIGUSR1 para bit 1  
    else
        kill(pid, SIGUSR2); // Enviar señal SIGUSR2 para bit 0
    usleep(1000); // Pequeña pausa para asegurar que el servidor procese la señal
}

void send_char(int pid, unsigned char character) //Enviar un carácter al servidor
{
    int j;

    j = 7;
    while (j >= 0) // Enviar cada bit del carácter actual
    {
        if ((character >> j) & 1) // Extraer el bit j-ésimo
            send_bit(pid, '1'); // Si el bit es 1
        else
            send_bit(pid, '0'); // Si el bit es 0
        j--;
    }
}

void send_message(int pid, const char *message) //Enviar un mensaje al servidor
{
    int i;

    i = 0;
    while (message[i]) // Mientras no se alcance el carácter nulo    
    {
        send_char(pid, message[i]); // Enviar el carácter actual
        i++;
    }
    send_char (pid, '\0'); //Carácter nulo indica fin de mensaje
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
    send_message(server_pid, argv[2]); // Enviar el mensaje al servidor
    return (0);
}
    