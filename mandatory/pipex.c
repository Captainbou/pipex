/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 22:53:05 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/12 22:48:43 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	processes(int *fd, char **v, char **env, int c)
{
	int	status;
	int	pid;
	int	pid1;

	pid = fork();
	if (pid < 0)
		close_exit(5, fd, NULL);
	if (pid == 0)
		process1(fd, v, env);
	pid1 = fork();
	if (pid1 < 0)
		close_exit(5, fd, NULL);
	if (pid1 == 0)
		last_process(fd, v, env, c);
	ft_close(fd);
	waitpid(pid, &status, 0);
	waitpid(pid1, &status, 0);
	return (status);
}

int	main(int c, char **v, char **env)
{
	int	fd[2];
	int	status;

	if (c != 5)
		return (1);
	if (pipe(fd) < 0)
		return (2);
	status = processes(fd, v, env, c);
	return (WEXITSTATUS(status));
}
