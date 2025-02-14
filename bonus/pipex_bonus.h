/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 22:12:59 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/14 16:40:08 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "../libft/libft.h"
# include <fcntl.h>
# include <stdio.h>

void	ft_exit(int exit_code, char *arg);
void	ft_quit(void);
void	close_exit(int exit_status, int fd[2][2], char *arg);
void	ft_close(int fd[2][2]);
void	ft_exit_failure_pipe(void);
void	heredoc(int fd[2][2], char **v);
void	last_process_heredoc(int fd[2][2], char **v, char **env, int c);
void	process1_heredoc(int fd[2][2], char **v, char **env);
void	free_array(char **str);
char	*process_helper(int j, char **v, char **env, char ***tmp);
void	if_not_found(char **tmp);
void	if_execve_failed(char *p, char **tmp);
void	dup_and_close(int in, int out, int fd[2][2]);
void	ft_close_single_pipe(int *fd);
void	process1(int fd[2][2], char **v, char **env);
void	last_process(int fd[2][2], char **v, char **env, int c);
void	process_in_middle_odd(int i, int fd[2][2], char **v, char **env);
void	process_in_middle_even(int i, int fd[2][2], char **v, char **env);
char	**ft_split_pipex(char const *s, char c);
#endif