/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 22:53:05 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/02 17:44:22 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void process1(int *fd,char **v,char **env)
{
    char *p;
    int fd_file1;
    char **tmp;
    
    fd_file1 = open(v[1],O_RDONLY);
    if(fd_file1 < 0)
        close_exit(4,fd);
    if(dup2(fd_file1,STDIN_FILENO) < 0)
        close_exit(6,fd);
    if(dup2(fd[1],STDOUT_FILENO) < 0)
        close_exit(6,fd);
    close(fd[0]);
    close(fd[1]);
    close(fd_file1);
    p = process1_helper(v,env,&tmp);
    if(!p)
        ft_exit(7);
    if(execve(p,tmp,env) < 0)
    {
        free(p);
        free_array(tmp);
        ft_exit(3);
    }
}

void last_process(int *fd,char **v,char **env)
{
    char **tmp;
    int fd_file2;
    char *p;

    fd_file2 = open(v[4],O_RDWR | O_CREAT | O_TRUNC);
    if(fd_file2 < 0)
        close_exit(4,fd);
    if(dup2(fd[0],STDIN_FILENO) < 0)
        close_exit(6,fd);
    if(dup2(fd_file2,STDOUT_FILENO) < 0)
        close_exit(6,fd);
    close(fd[1]);
    close(fd[0]);
    close(fd_file2);
    p = last_process_helper(v,env,&tmp);
    if(!p)
        ft_exit(127);
    if(execve(p,tmp,env) < 0)
    {
        free(p);
        free_array(tmp);
        ft_exit(3);
    }
}
void process_in_middle(int i,int *fd, char **v, char **env)
{
    char **tmp;
    char *p;
    if(dup2(fd[0],STDIN_FILENO) < 0)
    {
        ft_printf("here");
        close_exit(6,fd);
    }
    if(dup2(fd[1],STDOUT_FILENO) < 0)
        close_exit(6,fd);
    close(fd[1]);
    close(fd[0]);
    p = process_in_middle_helper(i,v,env,&tmp);
    if(!p)
        ft_exit(127);
    if(execve(p,tmp,env) < 0)
    {
        free(p);
        free_array(tmp);
        ft_exit(3);
    }
}

int main(int c, char **v, char **env)
{
    int fd[2];
    int pid;
    int i;
    int status;
    
    i = 2;
    while(i < c - 2)
    {
    if( 
        pipe(fd) == -1)
        ft_exit(1);
        pid = fork();
        if(pid < 0)
            close_exit(5,fd);
        if(pid != 0)
            ft_close(fd);
        if(pid == 0 && i == 2)
            process1(fd,v,env);
        else if (pid == 0 && i == (c - 2))
            last_process(fd,v,env);
        else if (pid == 0)
            process_in_middle(i,fd,v,env);
        waitpid(pid,&status,0);
        if(WEXITSTATUS(status))
            return(ft_close(fd),WEXITSTATUS(status));
        i++;
    }
        // pid = fork();
        // if(pid < 0)
        //     close_exit(5,fd);
        // if(pid == 0)
        //     last_process(fd,v,env);
        // waitpid(pid,&status,0);
        // if(WEXITSTATUS(status))
        //     return(WEXITSTATUS(status));
    
}
