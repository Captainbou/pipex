/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 22:53:05 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/12 20:08:42 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void if_not_found(char **tmp)
{
	char *p;
	
	if (!tmp || !*tmp)
		p = ft_strdup("");
	else
		p = ft_strdup(tmp[0]);
	free_array(tmp);
	ft_exit(127,p);
}
void if_execve_failed(char *p, char **tmp)
{
	free(p);
	free_array(tmp);
	ft_exit(3,NULL);
}
void dup_and_close(int in,int out,int **fd)
{
	if (dup2(in, STDIN_FILENO) < 0)
		close_exit(6, fd,NULL);
	if (dup2(out, STDOUT_FILENO) < 0)
		close_exit(6, fd,NULL);
	ft_close(fd);
}

void process1(int **fd, char **v, char **env)
{
	char *p;
	int fd_file1;
	char **tmp;

	fd_file1 = open(v[1], O_RDONLY);
	if (fd_file1 < 0)
		close_exit(4, fd,v[1]);
	dup_and_close(fd_file1,fd[0][1],fd);
	close(fd_file1);
	p = process1_helper(v, env, &tmp);
	if(!p)
		if_not_found(tmp);
	execve(p,tmp,env);
	if_execve_failed(p,tmp);
}
	
void last_process(int **fd, char **v, char **env, int c)
{
	char **tmp;
	int fd_file2;
	char *p;

	fd_file2 = open(v[c - 1],O_CREAT | O_RDWR | O_TRUNC,0644);
	if (fd_file2 < 0)
		close_exit(4, fd,v[c - 1]);
	if(c % 2 == 0)
		dup_and_close(fd[1][0],fd_file2,fd);
	else
		dup_and_close(fd[0][0],fd_file2,fd);
	close(fd_file2);
	p = last_process_helper(v, env, &tmp,c);
	if(!p)
		if_not_found(tmp);
	execve(p,tmp,env);
	if_execve_failed(p,tmp);
}

void process_in_middle_odd(int i, int **fd, char **v, char **env)
{
	char **tmp;
	char *p;
	
	dup_and_close(fd[0][0],fd[1][1],fd);
	p = process_in_middle_helper(i, v, env, &tmp);
	if(!p)
		if_not_found(tmp);
	execve(p,tmp,env);
	if_execve_failed(p,tmp);
}
void process_in_middle_even(int i, int **fd, char **v, char **env)
{
	char **tmp;
	char *p;
	
	dup_and_close(fd[1][0],fd[0][1],fd);
	p = process_in_middle_helper(i, v, env, &tmp);
	if(!p)
		if_not_found(tmp);
	execve(p,tmp,env);
	if_execve_failed(p,tmp);
}

void ft_close_single_pipe(int *fd)
{
	close(fd[0]);
	close(fd[1]);
}
void ft_exit_failure_pipe(int **fd,int i)
{
	perror("pipex");
	while(i)
	{
		free(fd[i]);
		i--;
	}
	free(fd);
	exit(1);
}
void alloc_fds(int *i,int ***fd,char **v)
{
	if(!ft_strncmp("here_doc",v[1],8))
		*i = 3;
	else
		*i = 2;
	*fd = malloc(2 * sizeof(int *));
	if(!fd)
		ft_quit();
	(*fd)[0] = malloc(2 * sizeof(int));
	if(!(*fd)[0])
		free(fd),ft_quit();
	(*fd)[1] = malloc(2 * sizeof(int));
	if(!(*fd)[1])
		free((*fd)[0]),free(fd),ft_quit();
	if (pipe((*fd)[0]) == -1)
		ft_exit_failure_pipe(*fd,2);
	if (pipe((*fd)[1]) == -1)
	{
		ft_close_single_pipe((*fd)[0]);
		ft_exit_failure_pipe(*fd,2);
	}
}

void close_between_processes(int **fd,	int i)
{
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
}

int processes_if_normal_case(int **fd, char **v,char **env,int c)
{
	int i;
	int status;
	int pid;
	
	i = 2;
	while (i < c - 1)
	{
		pid = fork();
		if (pid < 0)
			close_exit(5, fd,NULL);
		else if (pid == 0 && i == 2)
			process1(fd, v, env);
		else if (pid == 0 && i == (c - 2))
			last_process(fd, v, env, c);
		else if (pid == 0 && (i % 2) != 0)
			process_in_middle_odd(i, fd, v, env);
		else if (pid == 0 && (i % 2) == 0)
			process_in_middle_even(i, fd, v, env);
		close_between_processes(fd,i);
		waitpid(pid, &status, 0);
		i++;
	}
	return(status);
}
int processes_if_heredoc_case(int **fd, char **v,char **env,int c)
{
	int i;
	int status;
	int pid;
	
	i = 3;
	while (i < c - 1)
	{
		pid = fork();
		if (pid < 0)
			close_exit(5, fd,NULL);
		else if (pid == 0 && i == 3)
			process1_heredoc(fd, v, env);
		else if (pid == 0 && i == (c - 2))
			last_process_heredoc(fd, v, env, c);
		else if (pid == 0 && (i % 2) != 0)
			process_in_middle_odd(i, fd, v, env);
		else if (pid == 0 && (i % 2) == 0)
			process_in_middle_even(i, fd, v, env);
		close_between_processes(fd,i);
		waitpid(pid, &status, 0);
		i++;
	}
	return(status);
}

int main(int c, char **v, char **env)
{
	int **fd;
	int status;
	int i;
	
	if(c < 5)
		return(1);
	alloc_fds(&i,&fd,v);
	if(i == 2)
		status = processes_if_normal_case(fd, v, env, c);
	else
		status = processes_if_heredoc_case(fd, v, env, c);
	ft_close(fd);
	return (WEXITSTATUS(status));
}
