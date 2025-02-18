/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 22:53:05 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/18 14:00:00 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	alloc_fds(int *i, int fd[2][2], char **v)
{
	if (!ft_strncmp("here_doc", v[1], 8))
		*i = 3;
	else
		*i = 2;
	if (pipe(fd[0]) < 0)
		ft_exit_failure_pipe();
	if (pipe(fd[1]) < 0)
	{
		ft_close_single_pipe(fd[0]);
		ft_exit_failure_pipe();
	}
}

void	close_between_processes(int fd[2][2], int i)
{
	if (i % 2 == 0)
	{
		close(fd[1][1]);
		close(fd[1][0]);
		pipe(fd[1]);
	}
	else
	{
		close(fd[0][0]);
		close(fd[0][1]);
		pipe(fd[0]);
	}
}

int	processes_if_normal_case(int fd[2][2], char **v, char **env, int c)
{
	int	i;
	int	status;
	int	pid;

	i = 2;
	while (i < c - 1)
	{
		pid = fork();
		if (pid < 0)
			close_exit(5, fd, NULL);
		else if (pid == 0 && i == 2)
			process1(fd, v, env);
		else if (pid == 0 && i == (c - 2))
			last_process(fd, v, env, c);
		else if (pid == 0 && (i % 2) != 0)
			process_in_middle_odd(i, fd, v, env);
		else if (pid == 0 && (i % 2) == 0)
			process_in_middle_even(i, fd, v, env);
		close_between_processes(fd, i);
		i++;
	}
	waitpid(pid, &status, 0);
	while (waitpid(-1, NULL, 0) >= 0)
		;
	return (status);
}

int	processes_if_heredoc_case(int fd[2][2], char **v, char **env, int c)
{
	int	i;
	int	status;
	int	pid;

	i = 3;
	while (i < c - 1)
	{
		pid = fork();
		if (pid < 0)
			close_exit(5, fd, NULL);
		else if (pid == 0 && i == 3)
			process1_heredoc(fd, v, env);
		else if (pid == 0 && i == (c - 2))
			last_process_heredoc(fd, v, env, c);
		else if (pid == 0 && (i % 2) != 0)
			process_in_middle_odd(i, fd, v, env);
		else if (pid == 0 && (i % 2) == 0)
			process_in_middle_even(i, fd, v, env);
		close_between_processes(fd, i);
		i++;
	}
	waitpid(pid, &status, 0);
	while (waitpid(-1, NULL, 0) >= 0)
		;
	return (status);
}

int	main(int c, char **v, char **env)
{
	int	fd[2][2];
	int	status;
	int	i;

	if (!env || !*env)
		return (1);
	if (c < 5)
		return (2);
	alloc_fds(&i, fd, v);
	if (i == 2)
		status = processes_if_normal_case(fd, v, env, c);
	else
	{
		if (c < 6)
		{
			ft_close(fd);
			return (2);
		}
		status = processes_if_heredoc_case(fd, v, env, c);
	}
	ft_close(fd);
	return (WEXITSTATUS(status));
}
