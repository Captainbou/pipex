/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 17:37:34 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/02 22:23:15 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void ft_exit(int exit_code)
{
     perror("pipex");
    exit(exit_code);
}

void close_exit(int exit_status, int *fd)
{
    perror("pipex");
    close(fd[1]);
    close(fd[0]);
    exit(exit_status);
}

void ft_close(int *fd)
{
    close(fd[0]);
    close(fd[1]);
}
