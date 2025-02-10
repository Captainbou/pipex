/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_pipex.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 20:33:08 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/08 21:03:04 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	count_words(char const *s, char c)
{
	int	i;
	int	count;
	int	in_word;

	i = 0;
	count = 0;
	in_word = 0;
	while (s[i])
	{
		if (s[i] == '\'')
		{
			i++; 
			while (s[i] && s[i] != '\'')
				i++;
		}
		if (s[i] != c && s[i] != '\t' && in_word == 0)
		{
			count++;
			in_word = 1;
		}
		else if (s[i] == c || s[i] == '\t')
			in_word = 0;
		i++;
	}
	return (count);
}

void	free_arr(char **str, int i)
{
	while (i >= 0)
		free(str[i--]);
	free(str);
}

static char	**split_string(int a, char c, char **str, char *s)
{
	int	i;
	int	j;
	int	k;
	int f;

	i = 0;
	while (i < a)
	{
		k = 0;
		j = 0;
		f = 0;
		while (s[k] && (s[k] == c || s[k] == '\t'))
			k++;
		if(s[k] == '\'')
		{
			k++;
			j++;
			while (s[j + k] && s[j + k + 1] != '\'')
				j++;
			j++;
			f = 1;
		}
		else
		{
			while (s[j + k] && s[j + k] != c && s[k + j] != '\t')
				j++;
			f = 0;
		}
		str[i] = ft_substr(s, k, j);
		if (f == 1)
			k++;
		if (!str[i])
		{
			free_arr(str, i);
			return (NULL);
		}
		s = &s[j + k];
		i++;
	}
	return (str);
}

char	**ft_split_pipex(char const *s, char c)
{
	char	**str;
	int		count;

	if (!s || !*s)
		return (NULL);
	count = count_words(s, c);
	str = (char **)malloc((count + 1) * sizeof(char *));
	if (!str)
		return (NULL);
	if (!split_string(count, c, str, (char *)s))
		return (NULL);
	str[count] = NULL;
	return (str);
}
