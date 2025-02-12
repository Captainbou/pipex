/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 22:12:59 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/11 17:38:20 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../libft/libft.h"
#include <stdio.h>
#include <string.h>
#include <fcntl.h>

void	free_array(char **str);
char *check_exe_helper(char **tmp, char *exe);
char *check_exe(char *paths,char *exe);
char *process1_helper(char **v,char **env,char ***tmp);
char *last_process_helper(char **v,char **env,char ***tmp,int c);
void ft_exit(int exit_code,char *arg);
void close_exit(int exit_status, int **fd,char *arg);
void ft_close(int **fd);
char *process_in_middle_helper(int j,char **v,char **env,char ***tmp);
char *process1_helper_heredoc(char **v,char **env,char ***tmp);