/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 22:53:05 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/10 16:51:18 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void ff(){system("lsof -c pipex_bonus");}
void process1(int **fd, char **v, char **env)
{
	char *p;
	int fd_file1;
	char **tmp;

	fd_file1 = open(v[1], O_RDONLY);
	if (fd_file1 < 0)
		close_exit(4, fd);
	if (dup2(fd_file1, STDIN_FILENO) < 0)
		close_exit(6, fd);
	if (dup2(fd[0][1], STDOUT_FILENO) < 0)
		close_exit(6, fd);
	ft_close(fd);
	close(fd_file1);
	p = process1_helper(v, env, &tmp);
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
	
void last_process(int **fd, char **v, char **env, int c)
{
	char **tmp;
	int fd_file2;
	char *p;

	
	fd_file2 = open(v[c - 1],O_CREAT | O_RDWR | O_TRUNC,0644);
	if (fd_file2 < 0)
		close_exit(4, fd);
	if(c % 2 == 0)
	{
		if (dup2(fd[1][0], STDIN_FILENO) < 0)
			close_exit(6, fd);
	}
	else
	{
		if (dup2(fd[0][0], STDIN_FILENO) < 0)
			close_exit(6, fd);
	}
	if (dup2(fd_file2, STDOUT_FILENO) < 0)
		close_exit(6, fd);
	ft_close(fd);
	close(fd_file2);
	p = last_process_helper(v, env, &tmp,c);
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

void process_in_middle_odd(int i, int **fd, char **v, char **env)
{
	char **tmp;
	char *p;
	
	if (dup2(fd[0][0], STDIN_FILENO) < 0)
		close_exit(6, fd);
	if (dup2(fd[1][1], STDOUT_FILENO) < 0)
		close_exit(6, fd);
	ft_close(fd);
	p = process_in_middle_helper(i, v, env, &tmp);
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
void process_in_middle_even(int i, int **fd, char **v, char **env)
{
	char **tmp;
	char *p;
	
	if (dup2(fd[1][0], STDIN_FILENO) < 0)
		close_exit(6, fd);
	if (dup2(fd[0][1], STDOUT_FILENO) < 0)
		close_exit(6, fd);
	ft_close(fd);
	p = process_in_middle_helper(i, v, env, &tmp);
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
int main(int c, char **v, char **env)
{
	int **fd;
	int pid;
	int i;
	int status;
	atexit(ff);
	if(c < 5)
		return(1);
	fd = malloc(2 * sizeof(int *));
	fd[0] = malloc(2 * sizeof(int));
	fd[1] = malloc(2 * sizeof(int));
	i = 2;
	if (pipe(fd[0]) == -1 || pipe(fd[1]) == -1)
		ft_exit(1);
	while (i < c - 1)
	{
		pid = fork();
		if (pid < 0)
			close_exit(5, fd);
		if (pid == 0 && i == 2)
			process1(fd, v, env);
		else if (pid == 0 && i == (c - 2))
			last_process(fd, v, env, c);
		else if (pid == 0 && (i % 2) != 0)
			process_in_middle_odd(i, fd, v, env);
		else if (pid == 0 && (i % 2) == 0)
			process_in_middle_even(i, fd, v, env);
		if(i % 2 == 0)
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
		waitpid(pid, &status, 0);
		i++;
	}
	ft_close(fd);
	if (WEXITSTATUS(status))
		return (WEXITSTATUS(status));
}
