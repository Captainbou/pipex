/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 17:37:34 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/14 16:39:49 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	ft_exit(int exit_code, char *arg)
{
	if (arg)
	{
		ft_putstr_fd("pipex: ", 2);
		ft_putstr_fd(arg, 2);
		ft_putendl_fd(": command not found", 2);
		free(arg);
	}
	else
		perror("pipex");
	exit(exit_code);
}

void	ft_quit(void)
{
	perror("pipex");
	exit(1);
}

void	close_exit(int exit_status, int fd[2][2], char *arg)
{
	int	i;
	int	j;

	i = 0;
	if (arg)
	{
		ft_putstr_fd("pipex: ", 2);
		perror(arg);
	}
	else
		perror("pipex");
	while (i < 2)
	{
		j = 0;
		while (j < 2)
		{
			close(fd[i][j]);
			j++;
		}
		i++;
	}
	exit(exit_status);
}

void	ft_close(int fd[2][2])
{
	int	i;
	int	j;

	i = 0;
	while (i < 2)
	{
		j = 0;
		while (j < 2)
		{
			close(fd[i][j]);
			j++;
		}
		i++;
	}
}

void	ft_exit_failure_pipe(void)
{
	perror("pipex");
	exit(1);
}
