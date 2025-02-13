/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 22:12:59 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/13 18:09:47 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "../libft/libft.h"
# include <fcntl.h>
# include <stdio.h>

void	ft_exit(int exit_code, char *arg);
void	ft_quit(void);
void	close_exit(int exit_status, int **fd, char *arg);
void	ft_close(int **fd);
void	ft_exit_failure_pipe(int **fd, int i);
void	heredoc(int **fd, char **v);
void	last_process_heredoc(int **fd, char **v, char **env, int c);
void	process1_heredoc(int **fd, char **v, char **env);
void	free_array(char **str);
char	*process_helper(int j, char **v, char **env, char ***tmp);
void	if_not_found(char **tmp);
void	if_execve_failed(char *p, char **tmp);
void	dup_and_close(int in, int out, int **fd);
void	ft_close_single_pipe(int *fd);
void	process1(int **fd, char **v, char **env);
void	last_process(int **fd, char **v, char **env, int c);
void	process_in_middle_odd(int i, int **fd, char **v, char **env);
void	process_in_middle_even(int i, int **fd, char **v, char **env);
char	**ft_split_pipex(char const *s, char c);
#endif