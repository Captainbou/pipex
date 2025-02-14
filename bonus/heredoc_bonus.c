/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 20:06:54 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/14 16:34:32 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	heredoc(int fd[2][2], char **v)
{
	char	*p;

	if (dup2(fd[0][1], STDOUT_FILENO) < 0)
		close_exit(6, fd, NULL);
	while (1)
	{
		write(0, "> ", 2);
		p = get_next_line(0);
		if (!p)
			break ;
		if (p && !ft_strncmp(p, v[2], ft_strlen(p) - 1))
			break ;
		write(1, p, ft_strlen(p));
		free(p);
	}
	free(p);
	ft_close(fd);
	exit(0);
}

void	last_process_heredoc(int fd[2][2], char **v, char **env, int c)
{
	char	**tmp;
	int		fd_file2;
	char	*p;

	fd_file2 = open(v[c - 1], O_CREAT | O_RDWR | O_APPEND, 0644);
	if (fd_file2 < 0)
		close_exit(4, fd, v[c - 1]);
	if (c % 2 == 0)
		dup_and_close(fd[1][0], fd_file2, fd);
	else
		dup_and_close(fd[0][0], fd_file2, fd);
	if (dup2(fd_file2, STDOUT_FILENO) < 0)
		close_exit(6, fd, NULL);
	close(fd_file2);
	p = process_helper(c - 2, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}

void	process1_heredoc(int fd[2][2], char **v, char **env)
{
	char	*p;
	char	**tmp;
	int		pid;
	int		status;

	pid = fork();
	if (pid < 0)
		close_exit(5, fd, NULL);
	if (pid == 0)
		heredoc(fd, v);
	waitpid(pid, &status, 0);
	if (WEXITSTATUS(status))
		close_exit(6, fd, NULL);
	dup_and_close(fd[0][0], fd[1][1], fd);
	p = process_helper(3, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}
