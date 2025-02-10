/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 22:53:05 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/10 16:40:20 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void process1(int *fd,char **v,char **env)
{
    char *p;
    int fd_file1;
    char **tmp;
    
    fd_file1 = open(v[1],O_RDONLY);
    if(fd_file1 < 0)
        close_exit(1,fd);
    if(dup2(fd_file1,STDIN_FILENO) < 0)
        close_exit(6,fd);
    if(dup2(fd[1],STDOUT_FILENO) < 0)
        close_exit(6,fd);
    close(fd[0]);
    close(fd[1]);
    close(fd_file1);
    p = process1_helper(v,env,&tmp);
    if(!p)
    {
        free_array(tmp);
        ft_exit(127);
    }
    execve(p,tmp,env);
    free(p);
    free_array(tmp);
    ft_exit(3);
}

void process2(int *fd,char **v,char **env)
{
    char **tmp;
    int fd_file2;
    char *p;

    fd_file2 = open(v[4],O_CREAT | O_RDWR | O_TRUNC,0644);
    if(fd_file2 < 0)
        close_exit(1,fd);
    if(dup2(fd[0],STDIN_FILENO) < 0)
        close_exit(6,fd);
    if(dup2(fd_file2,STDOUT_FILENO) < 0)
        close_exit(6,fd);
    close(fd[1]);
    close(fd[0]);
    close(fd_file2);
    p = process2_helper(v,env,&tmp);
    if(!p)
    {
        free_array(tmp);
        ft_exit(127);
    }
    execve(p,tmp,env);
    free(p);
    free_array(tmp);
    ft_exit(3);
}

void ff()
{
    system("lsof -c pipex");
}

int main(int c, char **v, char **env)
{
    int fd[2];
    int pid1;
    int pid2;
    int status;
    atexit(ff);
    if(c != 5)
        exit(1);
    if(pipe(fd) == -1)
        ft_exit(1);
    pid1 = fork();
    if(pid1 < 0)
        close_exit(5,fd);
    if(pid1 == 0)
        process1(fd,v,env);
    pid2 = fork();
    if(pid2 < 0)
        close_exit(5,fd);
    if(pid2 == 0)
        process2(fd,v,env);
    ft_close(fd);
    waitpid(pid1,&status,0);
    waitpid(pid2,&status,0);
    return(WEXITSTATUS(status));
}
