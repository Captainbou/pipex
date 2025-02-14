/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 20:24:42 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/14 16:37:15 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	if_not_found(char **tmp)
{
	char	*p;

	if (!tmp || !*tmp)
		p = ft_strdup("");
	else
		p = ft_strdup(tmp[0]);
	free_array(tmp);
	ft_exit(127, p);
}

void	if_execve_failed(char *p, char **tmp)
{
	free(p);
	free_array(tmp);
	ft_exit(3, NULL);
}

void	dup_and_close(int in, int out, int fd[2][2])
{
	if (dup2(in, STDIN_FILENO) < 0)
		close_exit(6, fd, NULL);
	if (dup2(out, STDOUT_FILENO) < 0)
		close_exit(6, fd, NULL);
	ft_close(fd);
}

void	ft_close_single_pipe(int *fd)
{
	close(fd[0]);
	close(fd[1]);
}
