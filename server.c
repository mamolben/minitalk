#include <minitalk.h>

void handle_signal(int sig, siginfo_t *info, void *ucontext)
{
    static int bit_count;
    static unsigned char current_char;

   // bit_count = 0;
   // current_char = 0
    //(void)ucontext // Evitar advertencias de variables no utilizadas
    if (sig == SIGUSR1) //actualiza el bit
        character |= (1 << (7 - bit_count)); //SIGUSR1 es 1 
       // current_char |= (1 << (7 - bit_count)); //SIGUSR1 es 1 
        //si es SIGUSR2 es 0
    bit_count++;
    if (bit_count == 8) //si se reciben 8 bits, imprime el carácter
    {
        if (current_char == '\0') //Fin del mensaje
            write (STDOUT_FILENO, "\n", 1); //imprime una nueva línea   
        else
            write(STDOUT_FILENO, &current_char, 1); //imprime el carácter recibido
        bit_count = 0; //reinicia el contador de bits
        current_char = 0; //reinicia el carácter actual
    }
}

int main(void)
{
    struct sigaction sa;

    sa.sa_sigaction = handle_signal; //asigna la función de manejo de señales
    sa.sa_flags = SA_SIGINFO; //habilita el paso de información adicional a la función de manejo de señales
    sigemptyset(&sa.sa_mask); //inicializa el conjunto de señales a bloquear durante la ejecución del manejador
    ft_putstr("Server PID); //imprime el PID del servidor
    ft_putnbr(getpid()); 
    ft_putstr("\n");
    if (sigaction(SIGUSR1, &sa, NULL) == -1) //configura el manejador para SIGUSR1
    {
        perror("sigaction SIGUSR1");
        exit(EXIT_FAILURE);
    }
    if (sigaction(SIGUSR2, &sa, NULL) == -1) //configura el manejador para SIGUSR2
    {
        perror("sigaction SIGUSR2");
        exit(EXIT_FAILURE);
    }
    while (1) //bucle infinito para mantener el servidor en ejecución
        pause(); //espera a que llegue una señal

    return 0;
}
