/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 17:39:44 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/18 14:08:58 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	free_array(char **str)
{
	int	i;

	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}

char	*check_exe_helper(char **tmp, char *exe)
{
	int		i;
	char	*to_free;
	char	*str;

	str = NULL;
	i = 0;
	while (tmp[i])
	{
		to_free = str;
		str = ft_strjoin(tmp[i], "/");
		free(to_free);
		if (!str)
			return (free_array(tmp), NULL);
		to_free = str;
		str = ft_strjoin(str, exe);
		free(to_free);
		if (!str)
			return (free_array(tmp), NULL);
		if (!access(str, X_OK))
			return (str);
		i++;
	}
	return (free_array(tmp), free(str), NULL);
}

char	*check_ifdir(char *exe, char **arr)
{
	int	fd;

	fd = open(exe, O_DIRECTORY);
	if (fd < 0)
	{
		if (!access(exe, X_OK))
			return (ft_strdup(exe));
		ft_putstr_fd("pipex: ", 2);
		ft_putstr_fd(exe, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		free_array(arr);
		exit(127);
	}
	else
	{
		close(fd);
		ft_putstr_fd("pipex: ", 2);
		ft_putstr_fd(exe, 2);
		ft_putstr_fd(": is a directory\n", 2);
		free_array(arr);
		exit(126);
	}
	return (NULL);
}

char	*check_exe(char *paths, char *exe, char **arr)
{
	char	**tmp;

	if (exe[0] == '.' && exe[1] == '/')
		return (free(paths), ft_strdup(exe));
	if (exe[0] == '/')
		return (free(paths), check_ifdir(exe, arr));
	if (exe[0] == '.')
		return (free(paths), NULL);
	tmp = ft_split_pipex(paths, ':');
	free(paths);
	if (!tmp)
		return (NULL);
	return (check_exe_helper(tmp, exe));
}

char	*process_helper(int j, char **v, char **env, char ***tmp)
{
	int		i;
	char	*pth;

	i = 0;
	while (env[i])
	{
		if (!ft_strncmp(env[i], "PATH", 4))
			break ;
		i++;
	}
	if (!env[i])
		return (NULL);
	env[i] = &env[i][5];
	*tmp = ft_split_pipex(v[j], ' ');
	if (!*tmp || !*tmp[0])
		return (NULL);
	pth = ft_substr(env[i], 5, ft_str_len(env[i]) - 5);
	return (check_exe(pth, *tmp[0], *tmp));
}
