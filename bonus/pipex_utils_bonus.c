/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 17:39:44 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/12 20:13:28 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	free_array(char **str)
{
	int	i;

	i = 0;
    if(!str)
        return;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}

char *check_exe_helper(char **tmp, char *exe)
{
    int i;
    char *to_free;
    char *str;

    str = NULL;
    i = 0;
    while (tmp[i])
    {
        to_free = str;
        str = ft_strjoin(tmp[i],"/");
        free(to_free);
        if (!str)
            return (free_array(tmp),NULL);
        to_free = str;
        str = ft_strjoin(str,exe);
        free(to_free);
        if (!str)
            return (free_array(tmp),NULL);
        if(!access(str,X_OK))
            return(str);
        i++;
    }
    return (free_array(tmp),free(str),NULL);
}

char *check_exe(char *paths,char *exe)
{
    char **tmp;
    
    if(exe[0] == '/' && !access(exe,X_OK))
        return(ft_strdup(exe));
    if(exe[0] == '.' && !access(exe,X_OK))
        return(ft_strdup(exe));
    if(exe[0] == '.' || exe[0] == '/')
        return(NULL);
    tmp = ft_split(paths,':');
    free(paths);
    if (!tmp)
        return (NULL);
    return (check_exe_helper(tmp,exe));
}

char *process1_helper(char **v,char **env,char ***tmp)
{
    int i = 0;
    char *pth;

    while (env[i])
    {
        if (!ft_strncmp(env[i],"PATH",4))
            break ;
        i++;
    }
    env[i] = &env[i][5];
    *tmp = ft_split(v[2], ' ');
    if(!*tmp || !*tmp[0])
        return (NULL);
    pth = ft_substr(env[i],5,ft_str_len(env[i]) - 5);
    return (check_exe(pth,*tmp[0]));
}
char *process1_helper_heredoc(char **v,char **env,char ***tmp)
{
    int i = 0;
    char *pth;

    while (env[i])
    {
        if (!ft_strncmp(env[i],"PATH",4))
            break ;
        i++;
    }
    env[i] = &env[i][5];
    *tmp = ft_split(v[3], ' ');
    if(!*tmp || !*tmp[0])
        return (NULL);
    pth = ft_substr(env[i],5,ft_str_len(env[i]) - 5);
    return (check_exe(pth,*tmp[0]));
}

char *last_process_helper(char **v,char **env,char ***tmp, int c)
{
    int i = 0;
    char *pth;

    while (env[i])
    {
        if (!ft_strncmp(env[i],"PATH",4))
            break ;
        i++;
    }
    env[i] = &env[i][5];
    *tmp = ft_split(v[c - 2], ' ');
    if(!*tmp || !*tmp[0])
        return (NULL);
    pth = ft_substr(env[i],5,ft_str_len(env[i]) - 5);
    return (check_exe(pth,*tmp[0]));
}
char *process_in_middle_helper(int j,char **v,char **env,char ***tmp)
{
    int i = 0;
    char *pth;

    while (env[i])
    {
        if (!ft_strncmp(env[i],"PATH",4))
            break ;
        i++;
    }
    env[i] = &env[i][5];
    *tmp = ft_split(v[j], ' ');
    if(!*tmp || !*tmp[0])
        return (NULL);
    pth = ft_substr(env[i],5,ft_str_len(env[i]) - 5);
    return (check_exe(pth,*tmp[0]));
}
