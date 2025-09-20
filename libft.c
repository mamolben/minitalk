#include "minitalk.h"

int ft_putstr(char *str)
{
    while (*str)
    {
        write(1, str, 1);
        str++;
    }
}

int strlen(const char *str)
{
    int len;

    len = 0;
    while (str[len] != '\0')
        len++;
    return (len);
}

void ft_putnbr(int n)
{
    if (n < 0) // Manejo de números negativos
    {
        write(1, "-", 1);
        n = -n; // Convertir a positivo
    }
    if (n >= 10)
        ft_putnbr(n / 10); // Llamada recursiva para imprimir los dígitos anteriores
    c = (n % 10) + '0'; // Convertir el dígito actual a carácter
    write(1, &c, 1); // Imprimir el dígito actual
}

int ft_atoi(const char *str)
{
    int i;
    int sign;
    int result;

    i = 0;
    sign = 1;
    result = 0;

    while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13)) // Ignorar espacios en blanco
        i++;
    if (str[i] == '-' || str[i] == '+') // Manejar el signo
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9') // Convertir los dígitos a número
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return (result * sign); // Aplicar el signo al resultado final
}
