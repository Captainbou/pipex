/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 20:22:21 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/14 16:37:44 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	process1(int fd[2][2], char **v, char **env)
{
	char	*p;
	int		fd_file1;
	char	**tmp;

	fd_file1 = open(v[1], O_RDONLY);
	if (fd_file1 < 0)
		close_exit(4, fd, v[1]);
	dup_and_close(fd_file1, fd[0][1], fd);
	close(fd_file1);
	p = process_helper(2, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}

void	last_process(int fd[2][2], char **v, char **env, int c)
{
	char	**tmp;
	int		fd_file2;
	char	*p;

	fd_file2 = open(v[c - 1], O_CREAT | O_RDWR | O_TRUNC, 0644);
	if (fd_file2 < 0)
		close_exit(4, fd, v[c - 1]);
	if (c % 2 == 0)
		dup_and_close(fd[1][0], fd_file2, fd);
	else
		dup_and_close(fd[0][0], fd_file2, fd);
	close(fd_file2);
	p = process_helper(c - 2, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}

void	process_in_middle_odd(int i, int fd[2][2], char **v, char **env)
{
	char	**tmp;
	char	*p;

	dup_and_close(fd[0][0], fd[1][1], fd);
	p = process_helper(i, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}

void	process_in_middle_even(int i, int fd[2][2], char **v, char **env)
{
	char	**tmp;
	char	*p;

	dup_and_close(fd[1][0], fd[0][1], fd);
	p = process_helper(i, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}
