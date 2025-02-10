/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 17:37:34 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/10 16:45:18 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void ft_exit(int exit_code)
{
    perror("pipex");
    exit(exit_code);
}

void close_exit(int exit_status, int **fd)
{
    int  i;
    int  j;

    i = 0;
    perror("pipex");
    while (i < 2)
    {
        j = 0;
        while (j < 2)
        {
            close(fd[i][j]);
            j++;
        }
        free(fd[i]);
        i++;
    }
    free(fd);
    // close(fd[0][1]);
    // close(fd[1][1]);
    // close(fd[1][0]);
    // close(fd[0][0]);
    exit(exit_status);
}
void close_exit_(int exit_status, int fd)
{
    perror("pipex");
    close(fd);
    exit(exit_status);
}

void ft_close(int **fd)
{
    close(fd[0][1]);
    close(fd[1][0]);
    close(fd[0][0]);
    close(fd[1][1]);
}
