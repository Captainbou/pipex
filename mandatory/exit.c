/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 17:37:34 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/12 22:44:04 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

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

void	close_exit(int exit_status, int *fd, char *arg)
{
	if (arg)
	{
		ft_putstr_fd("pipex: ", 2);
		perror(arg);
	}
	else
		perror("pipex");
	close(fd[0]);
	close(fd[1]);
	exit(exit_status);
}

void	ft_close(int *fd)
{
	close(fd[0]);
	close(fd[1]);
}
