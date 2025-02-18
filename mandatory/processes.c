/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 20:22:21 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/17 19:20:10 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	process1(int *fd, char **v, char **env)
{
	char	*p;
	int		fd_file1;
	char	**tmp;

	tmp = NULL;
	fd_file1 = open(v[1], O_RDONLY);
	if (fd_file1 < 0)
		close_exit(4, fd, v[1]);
	dup_and_close(fd_file1, fd[1], fd);
	close(fd_file1);
	p = process_helper(2, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}

void	last_process(int *fd, char **v, char **env, int c)
{
	char	**tmp;
	int		fd_file2;
	char	*p;

	fd_file2 = open(v[c - 1], O_CREAT | O_RDWR | O_TRUNC, 0644);
	if (fd_file2 < 0)
		close_exit(4, fd, v[c - 1]);
	dup_and_close(fd[0], fd_file2, fd);
	close(fd_file2);
	p = process_helper(c - 2, v, env, &tmp);
	if (!p)
		if_not_found(tmp);
	execve(p, tmp, env);
	if_execve_failed(p, tmp);
}
