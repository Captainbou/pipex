/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 23:02:01 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/12 19:58:31 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include <stdio.h>
#include <fcntl.h>
#include <string.h>

void	free_array(char **str);
char *check_exe_helper(char **tmp, char *exe);
char *check_exe(char *paths,char *exe);
char *process1_helper(char **v,char **env,char ***tmp);
char *process2_helper(char **v,char **env,char ***tmp);
void ft_exit(int exit_code);
void close_exit(int exit_status, int *fd);
void ft_close(int *fd);
char	**ft_split_pipex(char const *s, char c);