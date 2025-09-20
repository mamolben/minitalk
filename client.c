#include <minitalk.h>

void send_bit (int pid, char bit) //Enviar un bit al servidor
{
    if (bit == '1')
        kill(pid, SIGUSR1); // Enviar señal SIGUSR1 para bit 1  
    else
        kill(pid, SIGUSR2); // Enviar señal SIGUSR2 para bit 0
}

void send_message(int pid, const char *message) //Enviar un mensaje al servidor
{
    int i;
    int j;
    unsigned char byte;

    i = 0;
    while (message[i] != '\0') // Mientras no lleguemos al final del mensaje    
    {
        byte = message[i];
        j = 7;
        while (j >= 0) // Enviar cada bit del carácter actual
        {
            if ((byte >> j) & 1) // Extraer el bit j-ésimo
                send_bit(pid, '1'); // Si el bit es 1
            else
            send_bit(pid, '0'); // Si el bit es 0
            j--;
        }
        i++;
    }
    send_message(pid, "\0"); // Enviar carácter nulo para indicar el fin del mensaje
}

int main(int argc, char **argv)
{
    if (argc != 3) // Verificar número correcto de argumentos
    {
        ft_putstr("Usage: ./client <server_pid> <message>\n");
        return (1);
    }       
    int server_pid = ft_atoi(argv[1]); // Convertir PID del servidor a entero
    if (server_pid <= 0) // Verificar que el PID sea válido
    {
        ft_putstr("Invalid server PID.\n");
        return (1);
    }
    send_message(server_pid, argv[2]); // Enviar el mensaje al servidor
    send_message(server_pid, "\0"); // Enviar carácter nulo para indicar el fin del mensaje
    return (0);
    