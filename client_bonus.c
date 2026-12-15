/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Asandy <abasifrekesandy@gmail.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/14 17:32:14 by Asandy            #+#    #+#             */
/*   Updated: 2022/08/14 17:32:14 by Asandy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <ctype.h>
#include <stdio.h>
#include <sys/types.h>
#include <signal.h>
#include "libft/libft.h"

int	g_len;

int	checkstr(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (isdigit(str[i]))
			i++;
		else
			return (0);
	}
	return (1);
}

void	acknow(int sig)
{
	if (sig == SIGUSR1)
	{
		ft_putstr_fd("Server received ", 1);
		ft_putnbr_fd(g_len, 1);
		ft_putstr_fd(" characters", 1);
	}
	exit (1);
}

void	send_data(int pid, char c)
{
	int	i;
	int	j;

	i = 7;
	j = 0;
	while (i >= 0)
	{
		if ((c >> i & 1) == 1)
			j = kill(pid, SIGUSR1);
		else
			j = kill(pid, SIGUSR2);
		usleep(150);
		i--;
	}
	if (j == -1)
	{
		ft_putstr_fd("Kill function failed to connect. Check PID.\n", 2);
		exit (1);
	}
}

int	main(int argc, char **argv)
{
	int	pid;
	int	i;

	i = 0;
	if (argc == 3)
	{
		if ((checkstr(argv[1])) != 1)
			ft_putstr_fd("Error: Invalid PID Format\n", 2);
		pid = ft_atoi(argv[1]);
		while (argv[2][i])
		{
			send_data(pid, argv[2][i]);
			i++;
		}
		send_data(pid, '\0');
		g_len = ft_strlen(argv[2]);
		signal(SIGUSR1, acknow);
		while (1)
			pause();
	}
	else
		ft_putendl_fd("Wrong number of arguments : ./client 'pid' 'text'", 2);
	return (0);
}
