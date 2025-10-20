#ifndef MINITALK_H
# define MINITALK_H
/*Library standar*/
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <signal.h>
/*Emular función*/
void    ft_putstr(char *str);
void    ft_putnbr(int n);
int     ft_atoi(const char *str);
void process_char(unsigned char character);

#endif
