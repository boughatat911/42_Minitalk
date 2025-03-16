/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 15:33:32 by nbougrin          #+#    #+#             */
/*   Updated: 2025/03/16 06:57:11 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>
#include "../ft_printf/ft_printf.h"

static int	g_countptr;

void	signal_handl(int signum, siginfo_t *info, void *vd)
{
	static char		result;
	static pid_t	pid;

	(void)vd;
	if (pid == 0)
		pid = info->si_pid;
	if (info->si_pid != pid)
	{
		pid = 0;
		g_countptr = 0;
		result = 0;
	}
	if (signum == SIGUSR2)
		result |= (0b10000000 >> g_countptr);
	if (++g_countptr == 8)
	{
		g_countptr = 0;
		if (result == '\0')
			return ;
		write (1, &result, 1);
		result = 0;
	}
}

int	main(void)
{
	struct sigaction	ssignal;

	ft_printf("Server PID →  %d\n", getpid());
	ssignal.sa_sigaction = signal_handl;
	ssignal.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &ssignal, 0);
	sigaction(SIGUSR2, &ssignal, 0);
	while (1)
		pause();
	return (0);
}
