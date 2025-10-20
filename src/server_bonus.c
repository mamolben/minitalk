#include "minitalk.h"

void handle_signal(int sig, siginfo_t *info, void *ucontext)
{
    static int bit_count;
    static unsigned char current_char;

    (void)ucontext; //Evitar advertencias de variables no utilizadas
    if (sig == SIGUSR1) //actualiza el bit
        current_char |= (1 << (7 - bit_count)); //SIGUSR1 es 1 
    bit_count++;
    if (bit_count == 8) //si es byte, imprime el carácter
    {
        process_char (current_char);
        bit_count = 0; //reinicia el contador de bits
        if (info && info->si_pid != 0)
            kill(info->si_pid, SIGUSR1); // Enviar ACK al cliente
        current_char = 0; //reinicia el carácter actual
    } 
}

int main(void)
{
    struct sigaction sa;

    sa.sa_sigaction = handle_signal; //asigna la función de manejo de señales
    sa.sa_flags = SA_SIGINFO; //habilita el paso de información adicional a la función de manejo de señales
    sigemptyset(&sa.sa_mask); //inicializa el conjunto de señales a bloquear durante la ejecución del manejador
    ft_putstr("Server PID"); //imprime el PID del servidor
    ft_putnbr(getpid()); 
    ft_putstr("\n");
    if (sigaction(SIGUSR1, &sa, NULL) == -1 || sigaction(SIGUSR2, &sa, NULL) == -1) //configura el manejador para SIGUSR1
    {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    while (1) //bucle infinito para mantener el servidor en ejecución
        pause(); //espera a que llegue una señal
    return 0;
}
